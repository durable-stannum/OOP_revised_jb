#include "MainMenu.hpp"
#include "ATMMenu.hpp"
#include "AdminMenu.hpp"
#include "Account.hpp"
#include "ATM.hpp"
#include "Bank.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <regex>

using namespace std;

// 생성자
MainMenu::MainMenu(Menu* menu) {

    delete this->atm_serial_nums;
    delete this->bank_names;
    delete this->account_nums;
    delete this->card_nums;
    delete this->transaction_ids; //메모리 누수 방지   

    this->account_nums = menu->getAccountNums();
    this->atm_serial_nums = menu->getATMSerialNums();
    this->bank_names = menu->getBankNames();
    this->card_nums = menu->getCardNums();
    this->transaction_ids = menu->getTransactionIds();
}

// 소멸자 추가
MainMenu::~MainMenu() {
    // MainMenu가 사라질 때, 부모 소멸자(~Menu)가 실행되면서 delete를 시도합니다.
    // 하지만 이 데이터의 진짜 주인은 'menu' 객체이거나 이미 삭제되었으므로,
    // MainMenu는 건드리지 못하게 포인터를 NULL로 만듭니다.
    this->atm_serial_nums = nullptr;
    this->bank_names = nullptr;
    this->account_nums = nullptr;
    this->card_nums = nullptr;
    this->transaction_ids = nullptr;
}

// [수정됨] 파일로부터 시스템 초기화
bool MainMenu::initFromFile(const string& filename) {
    ifstream fin(filename);
    
    if (!fin) {
        cerr << "Error: Could not open file " << filename << endl;
        return false;
    }

    int bankCount, accountCount, atmCount;
    
    if (!(fin >> bankCount >> accountCount >> atmCount)) {
        cerr << "Error: Invalid file format (Header)" << endl;
        return false;
    }

    cout << "Initializing System from '" << filename << "'..." << endl;
    cout << "Target: " << bankCount << " Banks, " << accountCount << " Accounts, " << atmCount << " ATMs." << endl;

    // 1. Bank 정보 로드
    for (int i = 0; i < bankCount; ++i) {
        string bankName;
        fin >> bankName;

        if (this->isBankExist(bankName)) {
            continue;
        }

        Bank* newBank = new Bank(bankName);
        // [수정] *newBank -> newBank (포인터 그대로 전달)
        this->addBank(bankName, newBank); 
    }

    // 2. Account 정보 로드
    for (int i = 0; i < accountCount; ++i) {
        string bankName, userName, accountNum, cardNum, password;
        long long balance;

        fin >> bankName >> userName >> accountNum >> balance >> cardNum >> password;

        if (!this->isBankExist(bankName)) {
            cerr << "Error: Bank '" << bankName << "' not found for account " << accountNum << endl;
            continue;
        }

        Account* newAccount = new Account(accountNum, password, cardNum, bankName, userName, balance);
        
        // [수정] *newAccount -> newAccount (포인터 그대로 전달)
        this->addAccount(accountNum, newAccount);
        this->addCard(cardNum, newAccount);
    }

    // 3. ATM 정보 로드
    for (int i = 0; i < atmCount; ++i) {
        string primaryBankName, serialNum, typeStr, langStr;
        int c50k, c10k, c5k, c1k;

        fin >> primaryBankName >> serialNum >> typeStr >> langStr 
            >> c50k >> c10k >> c5k >> c1k;

        if (!this->isBankExist(primaryBankName)) {
            cerr << "Error: Primary Bank '" << primaryBankName << "' not found for ATM " << serialNum << endl;
            continue;
        }

        Bank* primaryBank = this->getBank(primaryBankName); // getBank는 값 복사일 수 있으니 확인 필요하지만, 여기선 Bank 객체를 ATM 생성자에 값으로 넘긴다면 OK.
        // 만약 ATM 생성자가 Bank& 혹은 Bank*를 원한다면 주의. 
        // 작년 코드 ATM.hpp보면 `ATM(..., Bank primary_bank, ...)` 값으로 받음. 따라서 이건 유지.

        bool isMulti = (typeStr == "Multi");
        bool isBilingual = (langStr == "Bilingual");

        vector<long long> initialCash = { 
            (long long)c1k, 
            (long long)c5k, 
            (long long)c10k, 
            (long long)c50k 
        };

        // ATM 생성자 호출 (Bank 객체는 값으로 전달됨 - 작년 코드 기준)
        ATM* newATM = new ATM(serialNum, *primaryBank, isMulti, isBilingual, initialCash);
        
        // [수정] 포인터 전달은 맞음
        this->addATM(serialNum, newATM);
    }

    fin.close();
    cout << ">>> System Initialization Completed Successfully." << endl;
    return true;
}

void MainMenu::init() {
    while (true) {
        cout << "====================\n";
        cout << "1. Enter ATM Session\n";
        cout << "2. Enter Admin Session\n";
        cout << "0. Terminate Program\n";
        
        vector<int> available_menus = {1, 2, 0};
        int sel = menuInput(available_menus, false); 

        switch(sel) {
            case 0:
                cout << "Terminating Program..." << endl;
                return;
            case 1: {
                ATMMenu atm_menu(this);
                atm_menu.init();
                break;
            }
            case 2: {
                AdminMenu admin_menu(this);
                admin_menu.init();
                break;
            }
            default:
                cout << "Error: Invalid selection.\n";
                break;
        }
    }
}