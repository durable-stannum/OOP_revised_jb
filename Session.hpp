#pragma once
#include <iostream>
#include <vector>
#include "ATM.hpp"
#include "Text.hpp"
#include "Transaction.hpp"
#include "Account.hpp"

using namespace std;

class Session {
private:
    string card_num;
    vector<Transaction*> session_transactions;
    int withdrawal_count;
    bool is_korean;
    string bank_name;
public:
    const int MAX_WITHDRAWL_NUM;
    const int MAX_WITHDRAWL_CASH;
    const int MAX_DEPOSIT_CASH;
    const int MAX_DEPOSIT_CHECK;
    ATM* atm; // (포인터로 수정)
    Account* account; // (포인터로 수정)
    Session(Account* account, ATM* atm); // (포인터로 수정)
    bool getIsKorean();
    int getWithdrawalCount();
    Text changeLang();
    void addTransaction(Transaction* transaction); // (포인터로 수정)
    bool isPrimaryBank();
    vector<Transaction*> getSessionTransactions();
    void increaseWithdrawalCountByOne();
};