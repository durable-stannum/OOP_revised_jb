#pragma once
#include <string>
using namespace std;

class Account {
private:
    string account_num;
    string bank_name;
    string holder_name; //계좌주
    long long available_funds;
    string password;
    string card_num;
public:
    Account(string account_num, string password, string card_num, string bank_name, string holder_name, long long available_funds);
    string getAccountNum();
    string getBankName();
    string getHolderName();
    string getCardNum();
    long long getFunds();
    string getPassword();
    void withdrawFunds(long long money);
    void addFunds(long long money);
    bool authorize(string password);
};