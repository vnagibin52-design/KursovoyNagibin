#include "console_utils.h"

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

// пока играю в буфер консоли сохраняются все мои нажатия, чищу буфер в начале и конце игры
void flushInput() { FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE)); }


