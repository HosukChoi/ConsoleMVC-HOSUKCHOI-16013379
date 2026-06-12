#include "TodoModel.h"

void TodoModel::addItem(const std::string& title) {
    m_items.push_back(title);
}

bool TodoModel::removeItem(int index) {
    if (index < 0 || index >= static_cast<int>(m_items.size()))
        return false;
    m_items.erase(m_items.begin() + index);
    return true;
}

const std::vector<std::string>& TodoModel::getItems() const {
    return m_items;
}

std::optional<std::string> TodoModel::getItem(int index) const {
    if (index < 0 || index >= static_cast<int>(m_items.size()))
        return std::nullopt;
    return m_items[index];
}
