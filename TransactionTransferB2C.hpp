#pragma once
#include "Transaction.hpp"
#include <vector>

class TransactionTransferB2C : public Transaction { //계좌-은행 거래
private:
    string destination_account_num; // 송금 대상 계좌 번호
public:
    TransactionTransferB2C(long long transaction_id, string destination_account_num, long long amount, long long fee);
    vector<Text*> showTransaction() const override;
};