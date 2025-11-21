#pragma once
#include "Transaction.hpp"
#include "Menu.hpp"

class AdminMenu : public Menu {
public:
    AdminMenu(Menu* menu); // (포인터로 수정)
    ~AdminMenu();
    void showTransactionHistory();
    void init();
};