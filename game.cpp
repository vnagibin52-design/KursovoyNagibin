#include "game.h"
#include "config.h"
#include "console_utils.h"
#include "art.h"
#include "load.h"
#include "draw.h"

#include <filesystem>
#include <thread>


namespace fs = std::filesystem;

enum class State {  // состояния для игры
    Question,       // здесь будут работать только стрелки, сдвиг и escape
    Correct,        // здесь будет работать только enter и escape
    Exit            // условие для выхода из цикла и игры
};

namespace fs = std::filesystem;

bool runGame(){
        if (art.empty()) {
            SetConsoleOutputCP(currentCp);
            printUI(icu::UnicodeString::fromUTF8(
                std::string("Не удалось прочитать арт: ") + chosenFile));
            return false;
        }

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