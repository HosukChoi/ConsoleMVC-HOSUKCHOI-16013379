#pragma once
#include <string>
#include <vector>

class ConsoleView {
public:
    void showMenu() const;
    void showItems(const std::vector<std::string>& items) const;
    void showMessage(const std::string& message) const;
    std::string promptInput(const std::string& prompt) const;
    int promptIndex(const std::string& prompt) const;
};
