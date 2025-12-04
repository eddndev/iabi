#pragma once
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

namespace UI {
    // ANSI Color Codes
    const std::string RESET = "\033[0m";
    const std::string BLACK = "\033[30m";
    const std::string RED = "\033[31m";
    const std::string GREEN = "\033[32m";
    const std::string YELLOW = "\033[33m";
    const std::string BLUE = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN = "\033[36m";
    const std::string WHITE = "\033[37m";
    
    const std::string BOLD = "\033[1m";

    // Backgrounds
    const std::string BG_BLACK = "\033[40m";
    const std::string BG_RED = "\033[41m";
    const std::string BG_GREEN = "\033[42m";
    const std::string BG_YELLOW = "\033[43m";
    const std::string BG_BLUE = "\033[44m";
    const std::string BG_MAGENTA = "\033[45m";
    const std::string BG_CYAN = "\033[46m";
    const std::string BG_WHITE = "\033[47m";

    void clearScreen();
    void setCursorPosition(int x, int y);
    void printCentered(const std::string& text, int width);
    void drawHeader(const std::string& title);
    void sleep(int ms);
}
