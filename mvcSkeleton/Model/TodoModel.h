#pragma once
#include <optional>
#include <string>
#include <vector>

class TodoModel {
public:
    void addItem(const std::string& title);
    bool removeItem(int index);
    const std::vector<std::string>& getItems() const;
    std::optional<std::string> getItem(int index) const;

private:
    std::vector<std::string> m_items;
};
