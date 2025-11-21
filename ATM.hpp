#pragma once

#include <iostream>
#include <vector>
#include "Bank.hpp"

using namespace std;

class ATM {
private:
    const int CASH_LIMIT = 100'000;
    const int CHECK_LIMIT = 50;
    bool is_multi_bank; // Multi-Bank면 True, 아니면 False: 좀 더 나은 방법이 있지 않을까...
    bool is_bilingual;
    string serial_num;
    vector<long long> cash; // 각각 1000원 개수, 5000원 개수, 10000원 개수, 50000원 개수
    long long total_cash;
    Bank primary_bank;
public:
    ATM(string serial_num, Bank primary_bank, bool is_multi_bank, bool is_bilingual, vector<long long> cash);
    string getPrimaryBankName();
    bool getIsMultiBank();
    bool getIsBilingual();
    void deposit(vector<long long>& cash_in); // 성공적으로 들어갔으면 1, 아니면 0
    bool withdrawal(long long fund);
    vector<long long>& getCash();
    long long getTotalCash();
    // int dispense();
};