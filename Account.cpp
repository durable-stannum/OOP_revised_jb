#include "Account.hpp"
#include <iostream>
#include <string>

using namespace std;

Account::Account(string account_num, string password, string card_num, string bank_name, string holder_name, long long available_funds)
    : account_num(account_num), password(password), card_num(card_num), bank_name(bank_name), holder_name(holder_name), available_funds(available_funds) {}

string Account::getAccountNum() { return this->account_num; }
string Account::getCardNum() { return this->card_num; }
string Account::getBankName() { return this->bank_name; }
string Account::getHolderName() { return this->holder_name; }
long long Account::getFunds() { return this->available_funds; }
string Account::getPassword() { return this->password; }

void Account::withdrawFunds(long long money) {
    // Exception으로 available_funds < money인 경우 따로 처리해 주자: 어지간하면 withdrawFund() 실행 전에 확인 요망.
    this->available_funds -= money;
}

void Account::addFunds(long long money) {
    //long long overflow 처리
    if (money > 0 && this->available_funds > LLONG_MAX - money) {
        throw false;
    }
    this->available_funds += money;
}

bool Account::authorize(string pwd) { return pwd == password; }