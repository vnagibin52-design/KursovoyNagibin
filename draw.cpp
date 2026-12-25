#include "config.h"
#include "art.h"
#include "load.h"
#include "draw.h"

#include <iostream>

// функция для вывода текста в нужной кодировке
void printUI(const icu::UnicodeString& u) {
    std::cout << encode(u, modes[current].icuName) << "\n";
};
// функция для вывода рисунка с нужным сдвигом
void printArt() {
    std::cout << applyReverseShift(art, currentShift) << "\n";
};

// функция будет рисовать интерфейс и картинку
void redraw() {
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
