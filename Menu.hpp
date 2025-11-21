#pragma once
#include <iostream>
#include <unordered_map>
#include <map>
#include <regex>
#include "ATM.hpp"
#include "Bank.hpp"
#include "Account.hpp"
#include "Transaction.hpp"

using namespace std;

class Menu {
protected:
    static long long next_transaction_id;
    unordered_map<string, ATM*>* atm_serial_nums;
    unordered_map<string, Bank*>* bank_names;
    unordered_map<string, Account*>* account_nums;
    unordered_map<string, Account*>* card_nums;
    map<long long, Transaction*>* transaction_ids;
public:
    Menu();
    virtual ~Menu(); // (메모리 해제를 위한 가상 소멸자 추가)
    void init(); // 처음 시작했을 때 실행
    long long intInput(long long lim, bool is_korean); // 정수 입력
    string stringInput(regex pattern, bool is_korean); // 문자열 입력
    int menuInput(vector<int>& menu_num, bool is_korean); // 메뉴 입력
    ATM* getATM(string serial_num); // (포인터 반환으로 수정)
    Bank* getBank(string bank_name); // (포인터 반환으로 수정)
    Account* getAccount(string account_num); // (포인터 반환으로 수정)
    Account* getAccountByCardNum(string card_num); // (포인터 반환으로 수정)
    long long getNextTransactionId();
    void increaseNextTransactionByOne();

    bool isATMExist(string serial_num);
    bool isBankExist(string bank_name);
    bool isAccountExist(string account_num);
    bool isCardNumExist(string card_num);
    unordered_map<string, ATM*>* getATMSerialNums();
    unordered_map<string, Bank*>* getBankNames();
    unordered_map<string, Account*>* getAccountNums();
    unordered_map<string, Account*>* getCardNums();
    map<long long, Transaction*>* getTransactionIds();
    vector<Transaction*> getTransactions();

    void debugConsole();
    void addAccount(string account_num, Account* account); // (포인터로 수정)
    void addCard(string card_num, Account* account); // (포인터로 수정)
    void addATM(string atm_serial_num, ATM* atm);
    void addBank(string bank_name, Bank* bank); // (포인터로 수정)
    void addTransaction(Transaction* transaction); // (포인터로 수정)
};