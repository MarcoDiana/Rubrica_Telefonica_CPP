#pragma once
#include <windows.h>
#include <vector>
#include <string>
#include "Contact.hpp"

class ConsoleUI {
private:
    HANDLE hConsole;
    HANDLE hInput;
    int width, height;
    std::vector<CHAR_INFO> buffer;
    SMALL_RECT screenRect;

    // Helper per disegnare cornici
    void drawBox(int x, int y, int w, int h, WORD color, bool doubleLine = true);

public:
    ConsoleUI(int w = 80, int h = 25);
    void init();
    void cleanup();

    void clear();
    void drawText(int x, int y, const std::string& text, WORD color);
    void drawList(const std::vector<Contact>& list, int selectedIdx, int scrollOffset, const std::string& searchQuery);
    void render();
    int getInput();

    std::string inputDialog(const std::string& label, const std::string& defaultValue = "");

    void showDetails(const Contact& c);
};