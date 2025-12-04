#include "UI.hpp"
#include <iostream>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

namespace UI {

    void enableVirtualTerminal() {
        #ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut == INVALID_HANDLE_VALUE) return;
        DWORD dwMode = 0;
        if (!GetConsoleMode(hOut, &dwMode)) return;
        dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, dwMode);
        #endif
    }

    // Static block to enable colors on Windows start
    struct Initializer {
        Initializer() { enableVirtualTerminal(); }
    } initializer;

    void clearScreen() {
        std::cout << "\033[H\033[2J"; 
    }

    void setCursorPosition(int x, int y) {
        std::cout << "\033[" << y << ";" << x << "H";
    }

    void printCentered(const std::string& text, int width) {
        int padding = (width - text.length()) / 2;
        if (padding > 0) {
            std::cout << std::string(padding, ' ');
        }
        std::cout << text;
    }

    void drawHeader(const std::string& title) {
        std::cout << BOLD << MAGENTA << "========================================" << RESET << "\n";
        std::cout << BOLD << CYAN << "      " << title << RESET << "\n";
        std::cout << BOLD << MAGENTA << "========================================" << RESET << "\n\n";
    }

    void sleep(int ms) {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    }
}
