#pragma once
#include "Transaction.hpp"
#include <vector>

class TransactionWithdrawal : public Transaction { // 출금
private:
    string main_account_num; // 출금 계좌번호
public:
    TransactionWithdrawal(long long transaction_id, string main_account_num, long long amount, long long fee);
    vector<Text*> showTransaction() const override;
};