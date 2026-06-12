#pragma once
#include "../Model/TodoModel.h"
#include "../View/ConsoleView.h"

class AppController {
public:
    void run();

private:
    TodoModel   m_model;
    ConsoleView m_view;

    void handleAdd();
    void handleRemove();
    void handleList();
};
