#include "Transaction.hpp"
#include <iostream>
using namespace std;

Transaction::Transaction(long long transaction_id, Text transaction_type, long long fund, long long fee)
    : transaction_id(transaction_id), transaction_type(transaction_type), fund(fund), fee(fee) {};

const long long Transaction::getTransactionId() const { return transaction_id; }