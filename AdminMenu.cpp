#include "AdminMenu.hpp"
#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>
// #include <filesystem> // C++17 미지원 컴파일러면 주석 처리

using namespace std;

// 1. 생성자: 부모의 데이터 포인터 공유
AdminMenu::AdminMenu(Menu* menu) {
    // 자신의 빈 맵 삭제 (메모리 누수 방지)
    delete this->atm_serial_nums;
    delete this->bank_names;
    delete this->account_nums;
    delete this->card_nums;
    delete this->transaction_ids;

    // 부모(Menu)의 데이터 공유 받기
    this->account_nums = menu->getAccountNums();
    this->atm_serial_nums = menu->getATMSerialNums();
    this->bank_names = menu->getBankNames();
    this->card_nums = menu->getCardNums();
    this->transaction_ids = menu->getTransactionIds();
}

// 2. 소멸자: 데이터 공유 끊기 (안전 장치)
AdminMenu::~AdminMenu() {
    this->atm_serial_nums = nullptr;
    this->bank_names = nullptr;
    this->account_nums = nullptr;
    this->card_nums = nullptr;
    this->transaction_ids = nullptr;
}

// 3. 트랜잭션 히스토리 출력 및 저장 (작년 코드 로직 유지)
void AdminMenu::showTransactionHistory() {
    auto now = chrono::system_clock::now();
    auto in_time_t = chrono::system_clock::to_time_t(now);
    stringstream ss;
    // 날짜 포맷 설정
    ss << put_time(localtime(&in_time_t), "%Y-%m-%d_%H-%M-%S");
    
    // 파일 경로 설정 (output 폴더가 없으면 에러 날 수 있으니 주의)
    string filename = "TransactionHistory_" + ss.str() + ".txt"; 
    ofstream file(filename);

    if (file.is_open()) file << "======Transaction History======" << endl;
    
    // Menu 클래스의 getTransactions() 사용
    vector<Transaction*> transactions = getTransactions();
    
    cout << "Transaction Count: " << transactions.size() << "\n";
    
    for (auto transaction : transactions) {
        vector<Text*> summary = transaction->showTransaction();
        for (auto text : summary) {
            cout << text->getText() << "\n";
            if (file.is_open()) {
                file << text->getText() << endl;
            }
            delete text; // Text 객체 메모리 해제
        }
        cout << "\n";
        if (file.is_open()) file << endl;
    }

    if (file.is_open()) file.close();
    cout << "File Creation Complete at " << filename << "!\n";
}

// 4. 관리자 메뉴 진입점
void AdminMenu::init() {
    while(true) {
        cout << "====================\n";
        cout << "1. Transaction History\n";
        cout << "0. Terminate Admin Session\n";
        
        vector<int> available_menus = {1, 0};
        int sel = menuInput(available_menus, false); // 영어 모드

        switch(sel) {
            case 0:
                return; // 종료
            case 1:
                showTransactionHistory();
                break;
            default:
                cout << "Error: Invalid Input.\n";
                break;
        }
    }
}