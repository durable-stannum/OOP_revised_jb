#include "Session.hpp"
#include "ATM.hpp"
#include "Account.hpp"
#include "Text.hpp"
#include "Transaction.hpp"

// (포인터 및 MAX_DEPOSIT_CHECK 수정)
Session::Session(Account* account, ATM* atm)
    : account(account), atm(atm), MAX_WITHDRAWL_CASH(500'000), MAX_WITHDRAWL_NUM(3), MAX_DEPOSIT_CASH(50), MAX_DEPOSIT_CHECK(50), is_korean(false), withdrawal_count(0) {};

bool Session::getIsKorean() { return is_korean; }
int Session::getWithdrawalCount() { return withdrawal_count; }
Text Session::changeLang() {
    if (!atm->getIsBilingual()) return Text("This ATM is not Bilingual!\n", "해당 ATM기는 영어만 지원합니다. 이게 출력되면 이상한거겠죠???\n", is_korean);
    is_korean ^= 1;
    return Text("Language Change Done!\n", "언어 변경이 완료되었습니다!\n", is_korean);
}

void Session::addTransaction(Transaction* transaction) {
    session_transactions.push_back(transaction);
}

bool Session::isPrimaryBank() {
    return account->getBankName() == atm->getPrimaryBankName();
}

void Session::increaseWithdrawalCountByOne() { withdrawal_count++; }

vector<Transaction*> Session::getSessionTransactions() {
    return session_transactions;
}