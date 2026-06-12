#include "ConsoleView.h"
#include <iostream>

void ConsoleView::showMenu() const {
    std::cout << "\n=== Todo List ===\n"
              << "1. Add item\n"
              << "2. Remove item\n"
              << "3. List items\n"
              << "0. Exit\n"
              << "> ";
}

void ConsoleView::showItems(const std::vector<std::string>& items) const {
    if (items.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    for (int i = 0; i < static_cast<int>(items.size()); ++i)
        std::cout << "  [" << i << "] " << items[i] << "\n";
}

void ConsoleView::showMessage(const std::string& message) const {
    std::cout << message << "\n";
}

std::string ConsoleView::promptInput(const std::string& prompt) const {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

int ConsoleView::promptIndex(const std::string& prompt) const {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))
        return -1;
    try { return std::stoi(line); }
    catch (...) { return -1; }
}
