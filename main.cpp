#include <windows.h>
#include <iostream>
#include "console_utils.h"
#include "game.h"

int main() {
    bool success = false;

    {
        ConsoleGuard guard;
        flushInput();
        success = runGame();
    }

    flushInput();
    if (success) {
        printUnicode(L"\nИгра завершена.\n");
    } else {
        printUnicode(L"\nНе удалось прочитать арт.\n");
    }

    return 0;
}