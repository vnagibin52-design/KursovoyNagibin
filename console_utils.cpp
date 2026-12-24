#include "console_utils.h"
#include <filesystem>
#include <vector>

// штука, запоминает текущие кодировку консоли и восстанавливает при выходе
ConsoleGuard::ConsoleGuard() : in_(GetConsoleCP()), out_(GetConsoleOutputCP()) {}
ConsoleGuard::~ConsoleGuard() {
    SetConsoleCP(in_);
    SetConsoleOutputCP(out_);
}

// это при выходе из игры чтобы нормально писалася кириллица в консоль
void printUnicode(const std::wstring& text) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD written = 0;
    WriteConsoleW(h, text.c_str(),
                  static_cast<DWORD>(text.size()), &written, nullptr);
}

// для маленького шрифта в консоли(скорее всего не нужна)
void setSmallFont(int size) {
    CONSOLE_FONT_INFOEX cfi = {};
    cfi.cbSize = sizeof(cfi);
    cfi.dwFontSize.X = size;
    cfi.dwFontSize.Y = size;
    cfi.FontFamily = FF_MODERN;
    cfi.FontWeight = FW_NORMAL;
    wcscpy_s(cfi.FaceName, L"Consolas");
    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
}

// пока играю в буфер консоли сохраняются все мои нажатия, чищу буфер в начале и конце игры
void flushInput() { FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE)); }

namespace fs = std::filesystem;

// возвращает путь к папке с exe файлом, чтобы брать картинки
std::string getExeDir() {
    char path[MAX_PATH];
    GetModuleFileNameA(nullptr, path, MAX_PATH);
    return fs::path(path).parent_path().string();
}