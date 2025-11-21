#include "TransactionDeposit.hpp"
#include <string>

TransactionDeposit::TransactionDeposit(long long transaction_id, string main_account_num, long long amount, long long fee)
    : Transaction(transaction_id, Text("Deposit", "입금"), amount, fee) { // (원본 "출금" -> "입금"으로 수정)
    this->main_account_num = main_account_num;
};

vector<Text*> TransactionDeposit::showTransaction() const {
    vector<Text*> text_v;
    text_v.push_back(new Text(transaction_type));
    text_v.push_back(new Text("Transaction Id: " + to_string(transaction_id), "거래 Id: " + to_string(transaction_id)));
    text_v.push_back(new Text("Depositted Account Number: " + main_account_num, "입금 계좌번호: " + main_account_num));
    text_v.push_back(new Text("Transaction Fee: " + to_string(fee), "거래 수수료: " + to_string(fee)));
    text_v.push_back(new Text("Transaction Amount: " + to_string(fund), "거래 금액: " + to_string(fund)));
    return text_v;
}