#pragma once
#include "Menu.hpp"
#include "Session.hpp"
#include "Transaction.hpp"

class ATMMenu : public Menu {
public:
    ATMMenu(Menu* menu); // (포인터로 수정)
    ~ATMMenu();
    void init();
    ATM* enterATM(); // (포인터로 수정)
    void initSession(ATM* atm); // (포인터로 수정)
    void enterSession(Session* session); // (포인터로 수정)
    Transaction* withdrawalMenu(Session* session); // (포인터로 수정)
    Transaction* depositMenu(Session* session); // (포인터로 수정)
    Transaction* transferMenu(Session* session); // (포인터로 수정)
    void showTransactionSummary(Session* session); // (포인터로 수정)
};