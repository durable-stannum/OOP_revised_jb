#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "Menu.hpp"    // 작년 코드의 Menu 클래스 헤더
#include "Bank.hpp"    // 작년 코드의 Bank 클래스 헤더
#include "Account.hpp" // 작년 코드의 Account 클래스 헤더
#include "ATM.hpp"     // 작년 코드의 ATM 클래스 헤더

using namespace std;

class SystemSetup {
public:
    // Menu 객체의 참조를 받아, 파일 내용을 읽어 객체를 채워넣는 함수
    static void initializeSystem(Menu& menu, const string& filename) {
        ifstream fin(filename);
        
        // 1. 파일 열기 실패 시 예외 처리
        if (!fin) {
            cerr << "Error: Could not open file " << filename << endl;
            exit(1); 
        }

        int bankCount, accountCount, atmCount;
        
        // 2. 개수 정보 읽기 (헤더)
        if (!(fin >> bankCount >> accountCount >> atmCount)) {
            cerr << "Error: Invalid file format (Header)" << endl;
            return;
        }

        cout << "Loading System: " << bankCount << " Banks, " 
             << accountCount << " Accounts, " << atmCount << " ATMs..." << endl;

        // -------------------------------------------------------
        // 3. Bank 객체 생성 및 등록
        // -------------------------------------------------------
        for (int i = 0; i < bankCount; ++i) {
            string bankName;
            fin >> bankName;

            // Bank 객체 생성 (new)
            Bank* newBank = new Bank(bankName);
            
            // Menu(시스템)에 등록
            menu.addBank(bankName, newBank); // 작년 코드 addBank 시그니처 참고
            
            // 디버깅용 출력 (필요 시 주석 처리)
            // cout << "[Created Bank] " << bankName << endl;
        }

        // -------------------------------------------------------
        // 4. Account 객체 생성 및 등록
        // -------------------------------------------------------
        for (int i = 0; i < accountCount; ++i) {
            string bankName, userName, accountNum, cardNum, password;
            long long balance; // [중요] 금액은 반드시 long long 사용

            // 순서: 은행명 -> 사용자명 -> 계좌번호 -> 잔액 -> 카드번호 -> 비밀번호
            fin >> bankName >> userName >> accountNum >> balance >> cardNum >> password;

            // 은행 존재 여부 확인 (안전 장치)
            if (!menu.isBankExist(bankName)) {
                cerr << "Error: Bank '" << bankName << "' does not exist for account " << accountNum << endl;
                continue;
            }

            // Account 객체 생성
            // (작년 Account 생성자: 번호, 비번, 카드번호, 은행명, 이름, 잔액)
            Account* newAccount = new Account(accountNum, password, cardNum, bankName, userName, balance);

            // Menu(시스템)에 등록
            menu.addAccount(accountNum, newAccount); // 계좌 등록
            menu.addCard(cardNum, newAccount);       // 카드 번호로 계좌 찾기 위해 등록
            
            // cout << "[Created Account] " << accountNum << " (" << userName << ")" << endl;
        }

        // -------------------------------------------------------
        // 5. ATM 객체 생성 및 등록
        // -------------------------------------------------------
        for (int i = 0; i < atmCount; ++i) {
            string primaryBankName, serialNum, typeStr, langStr;
            int c50k, c10k, c5k, c1k;

            // 순서: 주거래은행 -> 시리얼 -> 타입 -> 언어 -> 현금(5만, 1만, 5천, 1천)
            fin >> primaryBankName >> serialNum >> typeStr >> langStr 
                >> c50k >> c10k >> c5k >> c1k;

            // (1) 주거래 은행 객체 가져오기
            if (!menu.isBankExist(primaryBankName)) {
                cerr << "Error: Primary Bank '" << primaryBankName << "' not found for ATM " << serialNum << endl;
                continue;
            }
            Bank* primaryBank = menu.getBank(primaryBankName);

            // (2) 속성 변환 (String -> Boolean)
            bool isMulti = (typeStr == "Multi");       // "Multi"면 true, "Single"이면 false
            bool isBilingual = (langStr == "Bilingual"); // "Bilingual"이면 true

            // (3) 현금 벡터 생성
            // 파일 순서: 50000 -> 10000 -> 5000 -> 1000
            // 내부 로직(작년 코드): index 0=1000, 1=5000, 2=10000, 3=50000 [중요!]
            vector<long long> initialCash = { 
                (long long)c1k, 
                (long long)c5k, 
                (long long)c10k, 
                (long long)c50k 
            };

            // ATM 객체 생성
            ATM* newATM = new ATM(serialNum, *primaryBank, isMulti, isBilingual, initialCash);

            // Menu(시스템)에 등록
            menu.addATM(serialNum, newATM);

            // cout << "[Created ATM] " << serialNum << " (" << typeStr << ")" << endl;
        }

        fin.close();
        cout << ">>> System Initialization Completed Successfully." << endl;
    }
};