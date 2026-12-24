#include "game.h"
#include "config.h"
#include "console_utils.h"
#include "art.h"

#include <unicode/unistr.h>
#include <iostream>
#include <string>
#include <random>
#include <vector>
#include <windows.h>
#include <filesystem>
#include <thread>
#include <chrono>

// уменьшить 
namespace fs = std::filesystem;

enum class State {  // состояния для игры
    Question,       // здесь будут работать только стрелки, сдвиг и escape
    Correct,        // здесь будет работать только enter и escape
    Exit            // условие для выхода из цикла и игры
};

// Берём случайный арт из списка файлов
static std::string pickRandomArt(const std::vector<std::string>& artFiles,
                                 std::mt19937& rng) {
    std::uniform_int_distribution<size_t> dist(0, artFiles.size() - 1);
    return artFiles[dist(rng)];
}

bool runGame(){
    

        std::string exeDir = getExeDir();
        std::vector<std::string> artFiles = {
            exeDir + "\\art3.txt", 
            exeDir + "\\art5.txt",    
            exeDir + "\\art6.txt",    
            exeDir + "\\art7.txt",    
        };

        // здесь я генерирую случайное число и вызываю функцию pickRandomArt
        std::mt19937 rng(std::random_device{}());
        std::string chosenFile = pickRandomArt(artFiles, rng);
        std::string art = readFile(chosenFile);

        size_t current = StartModeIndex;            // стартовая кодировка с которой начну игру
        int currentCp = modes[current].codePage;    // устанавливаю кодировку
        int currentShift = 0;                       // текущий сдвиг, в начале 0

        // функция для вывода текста в нужной кодировке
        auto printUI = [&](const icu::UnicodeString& u) {
            std::cout << encode(u, modes[current].icuName) << "\n";
        };
        // функция для вывода рисунка с нужным сдвигом
        auto printArt = [&]() {
            std::cout << applyReverseShift(art, currentShift) << "\n";
        };

        // функция будет рисовать интерфейс и картинку
        auto redraw = [&]() {
            system("cls");
            printArt();
            std::cout << "\n";
            printUI(icu::UnicodeString::fromUTF8("Подбери правильную кодировку!"));
            printUI(icu::UnicodeString::fromUTF8("< / >  сменить кодировку"));
            printUI(icu::UnicodeString::fromUTF8("+ / - — сдвиг символов (шифр Цезаря)"));
            printUI(icu::UnicodeString::fromUTF8("^  показать подсказку (текущая CP)"));
            printUI(icu::UnicodeString::fromUTF8("v  проверить ответ"));
            printUI(icu::UnicodeString::fromUTF8(
        "Кодировка: " + std::string(modes[current].label) +
        " | Сдвиг: " + (currentShift >= 0 ? "+" : "") + std::to_string(currentShift)));
        };

        if (art.empty()) {
            SetConsoleOutputCP(currentCp);
            printUI(icu::UnicodeString::fromUTF8(
                std::string("Не удалось прочитать арт: ") + chosenFile));
            return false;
        }

        // setSmallFont(5);
        SetConsoleOutputCP(currentCp);
        redraw();

        // тут играется игра
        State state = State::Question;
        while (state != State::Exit) {
            switch (state) {
            case State::Question:
                if (GetAsyncKeyState(VK_OEM_PLUS) & 0x8000) {   // + сдвиг вправо посмотреть откуда GetAsyncKeyState
                    if (currentShift < maxShift) {
                        currentShift++;
                        redraw();
                        std::this_thread::sleep_for(std::chrono::milliseconds(200));
                    }
                }

                if (GetAsyncKeyState(VK_OEM_MINUS) & 0x8000) {  // - сдвиг влево
                    if (currentShift > -maxShift) {
                        currentShift--;
                        redraw();
                        std::this_thread::sleep_for(std::chrono::milliseconds(200));
                    }
                }

                if (GetAsyncKeyState(VK_LEFT) & 0x8000) {       // стрелка влево, смена кодировки
                    current = (current + modeCount - 1) % modeCount;
                    currentCp = modes[current].codePage;
                    SetConsoleOutputCP(currentCp);
                    redraw();
                    std::this_thread::sleep_for(std::chrono::milliseconds(200));
                }

                if (GetAsyncKeyState(VK_RIGHT) & 0x8000) {      // стрелка вправо, смена кодировки
                    current = (current + 1) % modeCount;
                    currentCp = modes[current].codePage;
                    SetConsoleOutputCP(currentCp);
                    redraw();
                    std::this_thread::sleep_for(std::chrono::milliseconds(200));
                }

                if (GetAsyncKeyState(VK_UP) & 0x8000) {         // стрелка вверх, подсказка
                    std::string msg = "Текущая кодировка: " + std::to_string(currentCp) + "\n";
                    printUI(icu::UnicodeString::fromUTF8(msg));
                    std::this_thread::sleep_for(std::chrono::milliseconds(800));
                }

                if (GetAsyncKeyState(VK_DOWN) & 0x8000) {       // стрелка вниз, проверка ответа
                    std::string fileName = fs::path(chosenFile).filename().string();
                    auto it = artCorrectCodepage.find(fileName);
                    if (it != artCorrectCodepage.end()) {
                        std::string msg = "Правильная кодировка: " + std::to_string(it->second.first)
                                        + " и сдвиг " + std::to_string(it->second.second) + "\n";
                        printUI(icu::UnicodeString::fromUTF8(msg));
                    } else {
                        printUI(icu::UnicodeString::fromUTF8(
                            "Не найден ответ для файла: " + fileName));
                        state = State::Exit;
                        break;
                    }
                    if (currentCp == it->second.first && currentShift == it->second.second) {
                        printUI(icu::UnicodeString::fromUTF8("ВЕРНО! Кодировка и сдвиг угаданы."));
                        chosenFile = pickRandomArt(artFiles, rng);
                        art = readFile(chosenFile);
                        printUI(icu::UnicodeString::fromUTF8("Нажмите enter для продолжения"));
                        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                        state = State::Correct;
                        break;
                    } else {
                    std::string msg = "Не угадал. Текущая: " + std::to_string(currentCp)
                                    + " и сдвиг " + std::to_string(currentShift)
                                    + ". Попробуй ещё.\n";
                    printUI(icu::UnicodeString::fromUTF8(msg));
                    }  
                    std::this_thread::sleep_for(std::chrono::milliseconds(800));    
                }

                if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {     // escape, выход
                        state = State::Exit;
                        break;
                    }
            break;

            case State::Correct:
                if (GetAsyncKeyState(VK_RETURN) & 0x8000) {     // enter, продолжить игру
                    current = 5;                 
                    currentCp = modes[current].codePage;
                    currentShift = 0;     
                    SetConsoleOutputCP(currentCp);       
                    redraw();
                    state = State::Question;
                    break;
                }
                if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {     // escape, выход
                    state = State::Exit;
                    break;
                }
                break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
        return true;
}