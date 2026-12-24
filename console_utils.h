#pragma once
#include <windows.h>
#include <string>


class ConsoleGuard {
public:
    ConsoleGuard();
    ~ConsoleGuard();
    ConsoleGuard(const ConsoleGuard&) = delete;
    ConsoleGuard& operator=(const ConsoleGuard&) = delete;
private:
    UINT in_, out_;
};

void printUnicode(const std::wstring& text);

void setSmallFont(int size);
void flushInput();
std::string getExeDir();