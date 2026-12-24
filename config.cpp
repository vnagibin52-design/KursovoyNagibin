#include "config.h"

// тут массив с кодировками
const Mode modes[] = {
    {"UTF-8",        65001, "UTF-8 (65001)"},
    {"windows-1251", 1251,  "CP1251 (1251)"},
    {"IBM866",       866,   "CP866 (866)"},
    {"KOI8-R",       20866, "KOI8-R (20866)"},
    {"ISO-8859-5",   28595, "ISO-8859-5 (28595)"},
    {"IBM855",       855,   "CP855 (855)"},
};

const size_t modeCount = sizeof(modes) / sizeof(modes[0]);
const size_t StartModeIndex = 5;
const int maxShift = 5;

// тут правильные ответы для каждого арта
inline const std::unordered_map<std::string, std::pair<int, int>> artCorrectCodepage = {
    {"art3.txt", {65001, 2}},
    {"art5.txt", {866, -3}},
    {"art6.txt", {20866, 1}},
    {"art7.txt", {1251, 4}},
};