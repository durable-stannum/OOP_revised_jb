#pragma once
#include <iostream>
#include <vector>
#include "Text.hpp"
//#include "Account.hpp" 이거 들어가야하려나
using namespace std;

class Transaction {
protected:
    long long transaction_id;
    Text transaction_type; //거래 종류
    long long fund; //거래 금액
    long long fee;
public:
    Transaction(long long transaction_id, Text transaction_type, long long fund, long long fee);
    virtual vector<Text*> showTransaction() const = 0; // (순수 가상 함수)
    const long long getTransactionId() const;
};