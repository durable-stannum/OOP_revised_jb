#include "ATMMenu.hpp"
#include "Session.hpp"
#include "Text.hpp"
#include "Transaction.hpp"
#include "TransactionDeposit.hpp"
#include "TransactionTransferB2C.hpp"
#include "TransactionTransferC2C.hpp"
#include "TransactionWithdrawal.hpp"

ATMMenu::ATMMenu(Menu* menu) {
    delete this->atm_serial_nums;
    delete this->bank_names;
    delete this->account_nums;
    delete this->card_nums;
    delete this->transaction_ids;

    this->account_nums = menu->getAccountNums();
    this->atm_serial_nums = menu->getATMSerialNums();
    this->bank_names = menu->getBankNames();
    this->card_nums = menu->getCardNums();
    this->transaction_ids = menu->getTransactionIds();
}

ATMMenu::~ATMMenu() {
    this->atm_serial_nums = nullptr;
    this->bank_names = nullptr;
    this->account_nums = nullptr;
    this->card_nums = nullptr;
    this->transaction_ids = nullptr;
}

ATM* ATMMenu::enterATM() {
    cout << "====================\n";
    cout << "Enter the serial number of ATM\n";
    string serial_num = stringInput(regex("^[0-9]{6}$"), false);
    ATM* atm = getATM(serial_num);
    if (atm == nullptr) {
        cout << "Such serial number not exist!\n";
    }
    return (*atm_serial_nums)[serial_num];
}

Transaction* ATMMenu::withdrawalMenu(Session* session) {
    bool lang = session->getIsKorean();

    long long withdrawal_fee;
    if (session->isPrimaryBank()) withdrawal_fee = 1000;
    else withdrawal_fee = 2000;

    cout << "====================\n";
    cout << Text("How Much Do You Want to Withdraw?\n", "출금할 금액을 입력해 주세요.\n", lang);
    cout << Text("The maximum amount of cash withdrawal per transaction is 500,000 Won.\n", "한 번의 거래에서 출금 가능한 최대 한도는 500,000원입니다.\n", lang);
    cout << Text("Withdrawal fee of " + to_string(withdrawal_fee) + " will be paid from your withdrawal account.\n", "출금 수수료 " + to_string(withdrawal_fee) + "가 출금 계좌에서 함께 빠져나갑니다.\n", lang);
    long long fund = intInput(session->MAX_WITHDRAWL_CASH, lang);
    if (session->account->getFunds() < fund + withdrawal_fee) {
        throw Text("Insufficient Funds. Terminate Withdrawals...\n", "잔액이 부족합니다. 출금을 종료합니다...\n", lang);
    }

    if (session->atm->withdrawal(fund)) {
        string prev_fund_s = to_string(session->account->getFunds());
        session->account->withdrawFunds(fund + withdrawal_fee);
        string current_fund_s = to_string(session->account->getFunds());
        cout << Text("Withdrawal Successful!\n", "출금 성공!\n", lang);
        cout << Text("Previous Fund: " + prev_fund_s + " Won, Current Fund: " + current_fund_s + " Won\n", \
            "출금 전 계좌 총액: " + prev_fund_s + "원, 출금 후 계좌 총액: " + current_fund_s + "원\n", lang);
        session->increaseWithdrawalCountByOne();
        TransactionWithdrawal* transaction = new TransactionWithdrawal(getNextTransactionId(), session->account->getAccountNum(), fund, withdrawal_fee);
        increaseNextTransactionByOne();
        return transaction;
    }
    else {
        throw Text("Insufficient Cash in ATM. Please Try Another ATM.\n", "ATM기 내부의 현금 잔액이 부족합니다. 다른 ATM기를 사용해 주세요.\n", lang);
    }
}

Transaction* ATMMenu::depositMenu(Session* session) {
    bool lang = session->getIsKorean();
    cout << "====================\n";
    cout << Text("1. Deposit Cashes\n", "1. 현금 입금\n", lang);
    cout << Text("2. Deposit Checks\n", "2. 수표 입금\n", lang);
    cout << Text("0. Terminate Deposit\n", "0. 입금 취소\n", lang);
    vector<int> available_menus{ 1, 2, 0 };
    int sel = menuInput(available_menus, lang);
    vector<string> bills{ "1000", "5000", "10000", "50000" };
    switch (sel) {
    case 0: {
        return nullptr;
    }
    case 1: {
        vector<long long> amount(4);
        try {
            for (int i = 0; i < 4; i++) {
                string bill = bills[i];
                cout << Text("Insert " + bill + " Won bills.\n", bill + "원 지폐를 넣어주세요.\n", lang);
                amount[i] = intInput(LLONG_MAX, lang);
            }
            
            // (올해 수수료: 주 은행 0원, 타 은행 1,000원) [cite: 104-105]
            long long fee_val = (session->isPrimaryBank() ? 0 : 1000);
            string fee = to_string(fee_val);

            cout << Text("Insert Deposit fee of " + fee + " Won by cash\n", "입금 수수료 " + fee + "원을 현금으로 넣어주세요.\n", lang);
            cout << Text("1. Insert Deposit Fee\n", "1. 입금 수수료 납부\n", lang);
            cout << Text("2. Cancel Deposit\n", "2. 입금 취소\n", lang);
            vector<int> available_menus_fee{ 1, 2 }; // (변수명 수정)
            int sel_fee = menuInput(available_menus_fee, lang); // (변수명 수정)
            if (sel_fee == 2) return nullptr;
            
            long long sum = 0, fund_sum = 0;
            for (int i = 0; i < 4; i++) {
                sum += amount[i];
                fund_sum += stoll(bills[i]) * amount[i];
                if (fund_sum < 0 || (amount[i] > 0 && stoll(bills[i]) > LLONG_MAX / amount[i])) {
                    throw Text("Overflow Detected: Too many bills to insert!\n", "오버플로우 오류 발생: 투입한 지폐가 너무 많습니다!\n", lang);
                }
            }
            
            // (수수료 1000원일 때만 1000원권 추가)
            if (fee_val == 1000) amount[0]++;

            session->atm->deposit(amount);
            string prev_fund_s = to_string(session->account->getFunds());
            session->account->addFunds(fund_sum);
            string current_fund_s = to_string(session->account->getFunds());
            cout << Text("Deposit Successfully Complete!\n", "입금이 성공적으로 완료되었습니다!\n", lang);
            cout << Text("Previous Fund: " + prev_fund_s + " Won, Current Fund: " + current_fund_s + " Won\n", \
                "입금 전 계좌 총액: " + prev_fund_s + "원, 입금 후 계좌 총액: " + current_fund_s + "원\n", lang);
            TransactionDeposit* transaction = new TransactionDeposit(getNextTransactionId(), session->account->getAccountNum(), fund_sum, fee_val);
            increaseNextTransactionByOne();
            return transaction;
        }
        catch (bool check) {
            cout << Text("Overflow detected!\n", "오버플로우가 감지되었습니다!\n", lang);
            for (int i = 0; i < 4; i++) amount[i] *= -1;
            session->atm->deposit(amount); // (롤백)
        }
        catch (Text text) {
            cout << text.getText(lang);
            throw; // (세션 종료를 위해 예외 다시 던지기)
        }
        break;
    }
    case 2: {
        vector<long long> amount_fee(4, 0); // (0으로 초기화)
        try {
            cout << Text("Insert the Value of Check.\n", "수표의 금액을 입력해 주세요.\n", lang);
            long long amount = intInput(1'000'000'000'000'000, lang);
            if (amount < 100'000) {
                cout << Text("Amount of Check must be more than or equal to 100,000 Won!\n", "수표의 금액은 100,000원 이상이어야 합니다!\n", lang);
                return nullptr;
            }
            cout << Text("Insert the Number of Check.\n", "수표의 장수를 입력해 주세요.\n", lang);
            cout << Text("Maximum Number of Check Available per Transaction is " + to_string(session->MAX_DEPOSIT_CHECK) + ".\n", \
                "한 번의 거래에서 입금 가능한 수표의 장수는 최대 " + to_string(session->MAX_DEPOSIT_CHECK) + "장 입니다.\n", lang);
            long long number = intInput(session->MAX_DEPOSIT_CHECK, lang);
            
            // (올해 수수료: 주 은행 0원, 타 은행 1,000원) [cite: 104-105]
            long long fee_val = (session->isPrimaryBank() ? 0 : 1000);
            string fee = to_string(fee_val);

            cout << Text("Insert Deposit fee of " + fee + " Won by cash\n", "입금 수수료 " + fee + "원을 현금으로 넣어주세요.\n", lang);
            cout << Text("1. Insert Deposit Fee\n", "1. 입금 수수료 납부\n", lang);
            cout << Text("2. Cancel Deposit\n", "2. 입금 취소\n", lang);
            vector<int> available_menus_fee{ 1, 2 }; // (변수명 수정)
            int sel_fee = menuInput(available_menus_fee, lang); // (변수명 수정)
            if (sel_fee == 2) return nullptr;

            // (수수료 1000원일 때만 1000원권 추가)
            if (fee_val == 1000) amount_fee[0]++;

            session->atm->deposit(amount_fee);
            long long fund_sum = amount * number;
            string prev_fund_s = to_string(session->account->getFunds());
            session->account->addFunds(fund_sum);
            string current_fund_s = to_string(session->account->getFunds());
            cout << Text("Deposit Successfully Complete!\n", "입금이 성공적으로 완료되었습니다!\n", lang);
            cout << Text("Previous Fund: " + prev_fund_s + " Won, Current Fund: " + current_fund_s + " Won\n",
                "입금 전 계좌 총액: " + prev_fund_s + "원, 입금 후 계좌 총액: " + current_fund_s + "원\n", lang);
            TransactionDeposit* transaction = new TransactionDeposit(getNextTransactionId(), session->account->getAccountNum(), fund_sum, fee_val);
            increaseNextTransactionByOne();
            return transaction;
        }
        catch (bool check) {
            cout << Text("Overflow detected!\n", "오버플로우가 감지되었습니다!\n", lang);
            for (int i = 0; i < 4; i++) amount_fee[i] *= -1;
            session->atm->deposit(amount_fee); // (롤백)
        }
        catch (out_of_range except) {
            cout << Text("Out of range error detected!\n", "범위를 초과하는 연산이 감지되었습니다!\n", lang);
        }
        catch (Text text) {
            cout << text.getText(lang);
            throw; // (세션 종료를 위해 예외 다시 던지기)
        }
        break;
    }
    default: {
        cout << Text("Wrong Input Detected! This Output Shouldn't Exist:\n", "잘못된 입력이 감지되었습니다! 버그니까 고치세요..\n", lang);
        break;
    }
    }
    return nullptr;
}

Transaction* ATMMenu::transferMenu(Session* session) {
    bool lang = session->getIsKorean();
    cout << "====================\n";
    cout << Text("1. Account Transfer\n", "1. 계좌 송금\n", lang);
    cout << Text("2. Cash Transfer\n", "2. 무통장 송금\n", lang);
    cout << Text("0. Terminate Transfer\n", "0. 송금 취소\n", lang);
    vector<int> available_menus{ 1, 2, 0 };
    int sel = menuInput(available_menus, lang);
    if (sel == 0)
        return nullptr;
    vector<string> bills{ "1000", "5000", "10000", "50000" };
    cout << Text("Insert Destination Account Number.\n", "이체할 대상 계좌번호를 입력하세요.\n", lang);
    string account_num = stringInput(regex("^[0-9-]{12,14}$"), false);
    if (!isAccountExist(account_num)) {
        cout << Text("Destination Account Number not Exist. Please Try Again.\n", "대상 계좌 번호는 없는 계좌 번호입니다. 다시 한번 확인해 주세요.\n", lang);
        return transferMenu(session);
    }
    Account* destination_account = getAccount(account_num);
    if (destination_account == session->account) {
        cout << Text("Transferring to same account is not allowed.\n", "동일한 계좌로 송금은 허용되지 않습니다.\n", lang);
        return transferMenu(session);
    }

    // (올해 수수료 정책 적용) [cite: 108-111]
    long long transfer_fee = 0;
    string srcBank = session->account->getBankName();
    string destBank = destination_account->getBankName();
    string primaryBank = session->atm->getPrimaryBankName();

    if (sel == 1) { // 계좌 이체 [cite: 108-110]
        if (session->isPrimaryBank()) {
            if (srcBank == destBank) {
                transfer_fee = 1000;
            } else {
                transfer_fee = 2000;
            }
        } else {
            if (srcBank != primaryBank && destBank != primaryBank) {
                transfer_fee = 4000;
            } else {
                transfer_fee = 2000;
            }
        }
    } else { // 현금 이체 [cite: 111]
        transfer_fee = 2000;
    }

    switch (sel) {
    case 0: {
        break;
    }
    case 1: {
        long long fund = 0;
        try {
            cout << Text("Input Amount of Money to Transfer\n", "송금할 금액을 입력해 주세요.\n", lang);
            cout << Text("Transfer fee of " + to_string(transfer_fee) + " will be paid from source account.\n", to_string(transfer_fee) + "원의 이체 수수료가 계좌에서 함께 빠져나갑니다.\n", lang);
            fund = intInput(LLONG_MAX, lang);
            if (session->account->getFunds() < fund + transfer_fee) {
                throw Text("Insufficient Funds. Terminate Transfer...\n", "잔액이 부족합니다. 송금을 종료합니다...\n", lang);
            }
            string previous_source_fund_s = to_string(session->account->getFunds());
            string previous_destination_fund_s = to_string(destination_account->getFunds());
            session->account->withdrawFunds(fund + transfer_fee);
            destination_account->addFunds(fund);
            string current_source_fund_s = to_string(session->account->getFunds());
            string current_destination_fund_s = to_string(destination_account->getFunds());
            cout << Text("Transfer Successfully Completed!\n", "송금이 성공적으로 완료되었습니다!\n", lang);
            cout << Text("Previous Source Fund: " + previous_source_fund_s + " Won, Current Source Fund: " + current_source_fund_s + " Won\n", \
                "송금 전 출금계좌 총액: " + previous_source_fund_s + "원, 송금 후 출금계좌 총액: " + current_source_fund_s + "원\n", lang);
            cout << Text("Previous Destination Fund: " + previous_destination_fund_s + " Won, Current Destination Fund: " + current_destination_fund_s + " Won\n", \
                "송금 전 입금계좌 총액: " + previous_destination_fund_s + "원, 송금 후 입금계좌 총액: " + current_destination_fund_s + "원\n", lang);
            TransactionTransferC2C* transaction = new TransactionTransferC2C(getNextTransactionId(), session->account->getAccountNum(), destination_account->getAccountNum(), fund, transfer_fee);
            increaseNextTransactionByOne();
            return transaction;
            break;
        }
        catch (bool check) {
            cout << Text("Overflow detected!\n", "오버플로우가 감지되었습니다!\n", lang);
            session->account->addFunds(fund + transfer_fee); // (롤백)
        }
        catch (out_of_range except) {
            cout << Text("Out of range error detected!\n", "범위를 초과하는 연산이 감지되었습니다!\n", lang);
        }
        break; // (case 1의 break)
    }
    case 2: {
        vector<long long> amount(4);
        try {
            // (transfer_fee는 위에서 2000원으로 설정됨) [cite: 111]
            cout << Text("Insert Cash to Transfer\n", "송금하려는 금액의 지폐를 투입해주세요.\n", lang);
            for (int i = 0; i < 4; i++) {
                string bill = bills[i];
                cout << Text("Insert " + bill + " Won bills.\n", bill + "원 지폐를 넣어주세요.\n", lang);
                amount[i] = intInput(LLONG_MAX, lang);
            }
            string fee = to_string(transfer_fee);
            cout << Text("Insert Trasfer fee of " + fee + " Won by cash\n", "송금 수수료 " + fee + "원을 현금으로 넣어주세요.\n", lang);
            cout << Text("1. Insert Transfer Fee\n", "1. 송금 수수료 납부\n", lang);
            cout << Text("2. Cancel Transfer\n", "2. 송금 취소\n", lang);
            vector<int> available_menus_fee{ 1, 2 }; // (변수명 수정)
            int sel_fee = menuInput(available_menus_fee, lang); // (변수명 수정)
            if (sel_fee == 2)
                return nullptr;
            long long fund_sum = 0;
            for (int i = 0; i < 4; i++) {
                fund_sum += stoll(bills[i]) * amount[i];
                if (fund_sum < 0 || (amount[i] > 0 && stoll(bills[i]) > LLONG_MAX / amount[i])) {
                    throw Text("Overflow Detected: Too many bills to insert!\n", "오버플로우 오류 발생: 투입한 지폐가 너무 많습니다!\n", lang);
                }
            }
            amount[0] += 2; // (수수료 2000원 = 1000원 2장)
            session->atm->deposit(amount);
            destination_account->addFunds(fund_sum);
            cout << Text("Deposit Successfully Complete!\n", "송금이 성공적으로 완료되었습니다!\n", lang);
            TransactionTransferB2C* transaction = new TransactionTransferB2C(getNextTransactionId(), destination_account->getAccountNum(), fund_sum, transfer_fee);
            increaseNextTransactionByOne();
            return transaction;
            break;
        }
        catch (bool check) {
            cout << Text("Overflow detected!\n", "오버플로우가 감지되었습니다!\n", lang);
            for (int i = 0; i < 4; i++) amount[i] *= -1;
            session->atm->deposit(amount); // (롤백)
        }
        catch (out_of_range except) {
            cout << Text("Out of range error detected!\n", "범위를 초과하는 연산이 감지되었습니다!\n", lang);
        }
        catch (Text text) {
            cout << text.getText(lang);
            throw; // (세션 종료를 위해 예외 다시 던지기)
        }
    }
    }
    return nullptr;
}

void ATMMenu::showTransactionSummary(Session* session) {
    bool lang = session->getIsKorean();
    vector<Transaction*> session_transactions = session->getSessionTransactions();
    cout << Text("Transaction Summary\n", "거래 요약\n", lang);
    cout << Text("Transaction Count: " + to_string(session_transactions.size()) + "\n", "거래 횟수: " + to_string(session_transactions.size()) + "\n", lang);
    for (auto transaction : session_transactions) {
        vector<Text*> summary = transaction->showTransaction();
        for (auto text : summary) {
            cout << text->getText(lang) << "\n";
            delete text; // free memory:
        }
        cout << "\n";
    }
}

// (재귀 -> 반복문 및 예외 처리 수정)
void ATMMenu::enterSession(Session* session) {
    bool lang;
    Transaction* transaction = nullptr;

    while (true) {
        lang = session->getIsKorean();
        cout << "====================\n";
        cout << Text("1. Withdrawal\n", "1. 출금\n", lang);
        cout << Text("2. Deposit\n", "2. 입금\n", lang);
        cout << Text("3. Transfer\n", "3. 송금\n", lang);
        if (session->atm->getIsBilingual()) cout << Text("9. Change Language\n", "9. 언어 변경\n", lang);
        cout << Text("0. End ATM Session\n", "0. ATM 세션 종료\n", lang);
        vector<int> available_menus{ 1, 2, 3, 0 };
        if (session->atm->getIsBilingual()) available_menus.push_back(9);
        int sel = menuInput(available_menus, lang);

        transaction = nullptr;

        try {
            switch (sel) {
            case 1: {
                if (session->getWithdrawalCount() >= session->MAX_WITHDRAWL_NUM) {
                    cout << Text("Withdrawal limit exceeded: you already withdrawal 3 times!\n", "출금 한도 초과: 이미 이번 세션에서 3회 출금하셨습니다!\n", lang);
                }
                else if (session->atm->getTotalCash() == 0) {
                    cout << Text("There is no cash in ATM. Please try another ATM to withdrawal.\n", "현재 ATM기에 남아 있는 현금이 없습니다. 다른 ATM기를 사용해 주세요.\n", lang);
                }
                else {
                    transaction = withdrawalMenu(session);
                }
                break;
            }
            case 2: {
                transaction = depositMenu(session);
                break;
            }
            case 3: {
                transaction = transferMenu(session);
                break;
            }
            case 9: {
                cout << session->changeLang();
                break;
            }
            case 0: {
                showTransactionSummary(session);
                cout << Text("Terminating Session...\n", "세션을 종료합니다...\n", lang);
                return;
            }
            default: {
                cout << Text("Wrong Input Detected!\n", "잘못된 입력이 감지되었습니다!\n", lang);
                break;
            }
            }
        }
        catch (const Text& e) { // (예외 발생 시 세션 종료) [cite: 279]
            cout << e.getText(lang) << endl;
            cout << Text("An error occurred. Terminating session...\n", "오류가 발생했습니다. 세션을 종료합니다...\n", lang) << endl;
            return; // (세션 종료)
        }

        if (transaction != nullptr) {
            session->addTransaction(transaction);
            this->addTransaction(transaction);
        }
    }
}

void ATMMenu::initSession(ATM* atm) {
    cout << "====================\n";
    cout << "Insert your card number to begin the ATM Session!\n";
    string card_num = stringInput(regex("^[0-9-]{12,19}$"), false);
    if (!isCardNumExist(card_num)) {
        cout << "Invalid card: this card does not exist!\n";
        return;
    }
    Account* account = getAccountByCardNum(card_num);
    if (!atm->getIsMultiBank() && account->getBankName() != atm->getPrimaryBankName()) {
        cout << "Invalid card: this card belongs to the bank " << account->getBankName() << ", but this ATM only allows the bank " << atm->getPrimaryBankName() << "!\n";
        return;
    }
    int tries = 0;
    while (tries < 3) {
        tries++;
        cout << "Insert Password\n";
        string password = stringInput(regex("^[0-9]{4}$"), false);
        if (account->authorize(password)) {
            Session* session = new Session(getAccountByCardNum(card_num), atm);
            cout << "Session Successfully created!\n";
            enterSession(session);
            delete session;
            return;
        }
        else cout << "Wrong Password! Try again.\n";
    }
    cout << "Authorization Failed: 3 wrong password in a row!\n";
    return;
}

void ATMMenu::init() {
    ATM* atm = enterATM();
    if (atm == nullptr) {
        cout << "ATM enter not successful!\n";
        return;
    }
    cout << "ATM enter successful!\n";
    initSession(atm);
    return;
}