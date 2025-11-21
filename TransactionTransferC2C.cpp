#include "TransactionTransferC2C.hpp"
#include <vector>
#include <string>

TransactionTransferC2C::TransactionTransferC2C(long long transaction_id, string main_account_num, string destination_account_num, long long amount, long long fee)
    : Transaction(transaction_id, Text("Transfer_Account", "계좌 간 송금"), amount, fee) {
    this->main_account_num = main_account_num;
    this->destination_account_num = destination_account_num;
}

vector<Text*> TransactionTransferC2C::showTransaction() const {
    vector<Text*> text_v;
    text_v.push_back(new Text(transaction_type));
    text_v.push_back(new Text("Transaction Id: " + to_string(transaction_id), "거래 Id: " + to_string(transaction_id)));
    text_v.push_back(new Text("Source Account Number: " + main_account_num, "거래자 계좌번호: " + main_account_num));
    text_v.push_back(new Text("Transferred Account Number: " + destination_account_num, "송금 대상 계좌번호: " + destination_account_num));
    text_v.push_back(new Text("Transaction Fee: " + to_string(fee), "거래 수수료: " + to_string(fee)));
    text_v.push_back(new Text("Transaction Amount: " + to_string(fund), "거래 금액: " + to_string(fund)));
    return text_v;
}