#include "AppController.h"

void AppController::run() {
    while (true) {
        m_view.showMenu();
        int choice = m_view.promptIndex("");
        switch (choice) {
        case 1: handleAdd();    break;
        case 2: handleRemove(); break;
        case 3: handleList();   break;
        case 0: return;
        default: m_view.showMessage("Invalid choice."); break;
        }
    }
}

void AppController::handleAdd() {
    std::string title = m_view.promptInput("Enter title: ");
    if (title.empty()) {
        m_view.showMessage("Title cannot be empty.");
        return;
    }
    m_model.addItem(title);
    m_view.showMessage("Added.");
}

void AppController::handleRemove() {
    handleList();
    int index = m_view.promptIndex("Enter index to remove: ");
    if (m_model.removeItem(index))
        m_view.showMessage("Removed.");
    else
        m_view.showMessage("Invalid index.");
}

void AppController::handleList() {
    m_view.showItems(m_model.getItems());
}
