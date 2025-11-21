#pragma once
#include "Transaction.hpp"
#include <vector> // (cpp 파일에만 있었으나 hpp에도 추가)

class TransactionTransferC2C : public Transaction { //계좌-계좌 송금
private:
    string main_account_num; // 주요 거래 주체자 계좌번호
    string destination_account_num; // 송금 대상 계좌 번호
public:
    TransactionTransferC2C(long long transaction_id, string main_account_num, string destination_account_num, long long amount, long long fee);
    vector<Text*> showTransaction() const override;
};