#include <iostream>
#include "Menu.hpp"
#include "MainMenu.hpp"
#include "AdminMenu.hpp"
#include "ATMMenu.hpp"
#include "Transaction.hpp"

Menu::Menu() {
    atm_serial_nums = new unordered_map<string, ATM*>();
    bank_names = new unordered_map<string, Bank*>();
    account_nums = new unordered_map<string, Account*>();
    card_nums = new unordered_map<string, Account*>();
    transaction_ids = new map<long long, Transaction*>();
}

// (모든 동적 할당된 객체 및 맵을 해제하는 소멸자)
Menu::~Menu() {
    // 1. ATM 객체 해제
    // 반드시 포인터가 nullptr이 아닌지 확인해야 함!
    if (atm_serial_nums != nullptr) {
        for (auto const& [key, val] : *atm_serial_nums) {
            delete val; // 실제 ATM 객체 삭제
        }
        delete atm_serial_nums; // 맵 자체 삭제
    }

    // 2. Bank 객체 해제
    if (bank_names != nullptr) {
        for (auto const& [key, val] : *bank_names) {
            delete val;
        }
        delete bank_names;
    }

    // 3. Account 객체 해제
    if (account_nums != nullptr) {
        for (auto const& [key, val] : *account_nums) {
            delete val;
        }
        delete account_nums;
    }

    // 4. Transaction 객체 해제
    if (transaction_ids != nullptr) {
        for (auto const& [key, val] : *transaction_ids) {
            delete val;
        }
        delete transaction_ids;
    }

    // 5. card_nums 맵 해제
    // (작성하신 대로 내부 Account 객체는 위 3번에서 이미 지웠으므로, 껍데기(맵)만 지웁니다)
    if (card_nums != nullptr) {
        delete card_nums; 
    }
}

void Menu::debugConsole() {
    cout << "====Debug Console====\n";
    cout << "Total ATMs: " << atm_serial_nums->size() << "\n";
    cout << "ATM List\n";
    vector<string> bills{ "1000", "5000", "10000", "50000" };
    for (auto const& [serial_num, atm] : *atm_serial_nums) {
        cout << "SN:" << serial_num << "\n";
        cout << "Language Type: " << (atm->getIsBilingual() ? "Bilingual\n" : "Unilingual\n");
        cout << "ATM Type: " << (atm->getIsMultiBank() ? "Multi Bank Type\n" : "Single Bank Type\n");
        cout << "Remaining Cashes\n";
        vector<long long> cash = atm->getCash(); // (getCash()가 참조를 반환하면 const&가 더 효율적)
        for (int i = 0; i < 4; i++) {
            cout << "KRW " << bills[i] << ": " << cash[i] << "\n";
        }
        cout << "\n";
    }
    cout << "\n";
    cout << "Total Accounts: " << account_nums->size() << "\n";
    cout << "Account List\n";
    for (auto const& [account_num, account] : *account_nums) {
        cout << "Account Number: " << account_num << "\n";
        cout << "Holder Name: " << account->getHolderName() << "\n";
        cout << "Bank name: " << account->getBankName() << "\n";
        cout << "Available Funds: " << account->getFunds() << "\n";
        cout << "Card Number for Account: " << account->getCardNum() << "\n";
        cout << "\n";
    }
    return;
}

int Menu::menuInput(vector<int>& menu_num, bool is_korean) {
    string s;
    cout << Text("Input: ", "입력: ", is_korean);
    cin >> s;
    while (s == "/") {
        debugConsole();
        return menuInput(menu_num, is_korean);
    }
    regex int_pattern("^[0-9]+$");
    if (!regex_match(s, int_pattern)) {
        cout << Text("You Must Input Integers Only!\n", "정수만 입력해 주세요!\n", is_korean);
        return menuInput(menu_num, is_korean);
    }
    if (s.length() > 18) { // (long long 범위 고려)
        cout << Text("Input Number is Too Long!\n", "입력된 정수가 너무 큽니다!\n", is_korean);
        return menuInput(menu_num, is_korean);
    }
    long long num = stoll(s);
    for (auto available_menu : menu_num) {
        if (available_menu == num) return num;
    }
    cout << Text("Menu Input Not Exist!\n", "존재하지 않는 메뉴 번호입니다!\n", is_korean);
    return menuInput(menu_num, is_korean);
}

long long Menu::intInput(long long lim, bool is_korean) {
    string s;
    cout << Text("Input: ", "입력: ", is_korean);
    cin >> s;
    while (s == "/") {
        debugConsole();
        return intInput(lim, is_korean);
    }
    regex int_pattern("^[0-9]+$");
    if (!regex_match(s, int_pattern)) {
        cout << Text("You Must Input Integers Only!\n", "정수만 입력해 주세요!\n", is_korean);
        return intInput(lim, is_korean);
    }
    
    try { // (stoll 예외 처리 추가)
        long long num = stoll(s);
        if (s.length() > 18 || num > lim) {
            cout << Text("Input Value Too Big: Up to " + to_string(lim) + " is Available.\n", "입력된 정수가 너무 큽니다: " + to_string(lim) + " 이하의 값만 입력해 주세요.\n", is_korean);
            return intInput(lim, is_korean);
        }
        return num;
    } catch (const std::out_of_range& e) {
        cout << Text("Input Number is Too Long!\n", "입력된 정수가 너무 큽니다!\n", is_korean);
        return intInput(lim, is_korean);
    }
}

string Menu::stringInput(regex pattern, bool is_korean) {
    string s;
    cout << Text("Input: ", "입력: ", is_korean);
    cin >> s;
    if (s == "/") {
        debugConsole();
        return stringInput(pattern, is_korean);
    }
    if (!regex_match(s, pattern)) {
        cout << Text("Please Input Valid String!\n", "주어진 조건에 맞게 값을 입력해 주세요.\n", is_korean);
        return stringInput(pattern, is_korean); // (원본 코드는 유효하지 않아도 s를 반환했으나, 재귀 호출로 수정)
    }
    return s;
}

ATM* Menu::getATM(string serial_num) {
    if (!isATMExist(serial_num)) return nullptr;
    return (*atm_serial_nums)[serial_num];
}
Bank* Menu::getBank(string bank_name) {
    if (!isBankExist(bank_name)) return nullptr;
    return (*bank_names)[bank_name];
}
Account* Menu::getAccount(string account_num) {
    if (!isAccountExist(account_num)) return nullptr;
    return (*account_nums)[account_num];
}
Account* Menu::getAccountByCardNum(string card_num) {
    if (!isCardNumExist(card_num)) return nullptr;
    return (*card_nums)[card_num];
}

bool Menu::isATMExist(string serial_num) { return atm_serial_nums->find(serial_num) != atm_serial_nums->end(); }
bool Menu::isBankExist(string bank_name) { return bank_names->find(bank_name) != bank_names->end(); }
bool Menu::isAccountExist(string account_num) { return account_nums->find(account_num) != account_nums->end(); }
bool Menu::isCardNumExist(string card_num) { return card_nums->find(card_num) != card_nums->end(); }

unordered_map<string, ATM*>* Menu::getATMSerialNums() { return atm_serial_nums; }
unordered_map<string, Bank*>* Menu::getBankNames() { return bank_names; }
unordered_map<string, Account*>* Menu::getAccountNums() { return account_nums; }
unordered_map<string, Account*>* Menu::getCardNums() { return card_nums; }
map<long long, Transaction*>* Menu::getTransactionIds() { return transaction_ids; }

vector<Transaction*> Menu::getTransactions() {
    vector<Transaction*> transactions;
    for (auto const& [transaction_id, transaction] : *transaction_ids)
        transactions.push_back(transaction);
    return transactions;
}

void Menu::addAccount(string account_num, Account* account) {
    (*account_nums)[account_num] = account;
}
void Menu::addCard(string card_num, Account* account) {
    (*card_nums)[card_num] = account;
}
void Menu::addATM(string atm_serial_num, ATM* atm) {
    (*atm_serial_nums)[atm_serial_num] = atm;
}
void Menu::addBank(string bank_name, Bank* bank) { // (포인터로 수정)
    (*bank_names)[bank_name] = bank;
}

void Menu::init() {
    MainMenu main_menu(this);
    //main_menu.init(this);
}

long long Menu::next_transaction_id = 1;
void Menu::increaseNextTransactionByOne() { next_transaction_id += 1; }
long long Menu::getNextTransactionId() { return next_transaction_id; }

void Menu::addTransaction(Transaction* transaction) {
    (*transaction_ids)[transaction->getTransactionId()] = transaction;
}