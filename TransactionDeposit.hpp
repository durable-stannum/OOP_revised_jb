#pragma once
#include "Transaction.hpp"
#include <vector>

class TransactionDeposit : public Transaction { // 입금
private:
    string main_account_num; // 입금 계좌번호
public:
    TransactionDeposit(long long transaction_id, string main_account_num, long long amount, long long fee);
    vector<Text*> showTransaction() const override;
};