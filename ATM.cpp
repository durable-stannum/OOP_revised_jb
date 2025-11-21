#include "ATM.hpp"
#include "Text.hpp"

ATM::ATM(string serial_num, Bank primary_bank, bool is_multi_bank, bool is_bilingual, vector<long long> cash)
    :serial_num(serial_num), primary_bank(primary_bank), is_multi_bank(is_multi_bank), is_bilingual(is_bilingual), cash(cash) {
    total_cash = 0; // (원본 코드[cite: 1510-1517]에는 초기화가 없으나, 논리적 오류 방지를 위해 추가)
    total_cash += cash[0] * 1000;
    total_cash += cash[1] * 5000;
    total_cash += cash[2] * 10000;
    total_cash += cash[3] * 50000;
};

string ATM::getPrimaryBankName() {
    Bank bank = this->primary_bank;
    return bank.getName(); // (원본 코드[cite: 1521]의 bank->getName()은 컴파일 오류이므로 .getName()으로 수정)
}

bool ATM::getIsMultiBank() { return is_multi_bank; }
bool ATM::getIsBilingual() { return is_bilingual; }

void ATM::deposit(vector<long long>& cash_in) {
    // Exception에서 cash_in이 4 이하인지 체크하는 기능 넣으면 좋겠다
    if (cash_in.size() != 4) throw Text("Error Occured! Size of Cash != 4\n", "에러가 발생했습니다! 입금하려는 돈 슬롯이 4개가 아닙니다!\n");
    long long sum = 0;
    for (int i = 0; i < 4; i++) {
        if (cash[i] + cash_in[i] > CASH_LIMIT) throw Text("Error Occured while deposit: ATM Cash Limit Exceeded: Try Another ATM!\n", "현금 투입 중 오류가 발생했습니다: ATM의 현금 보유 장수를 넘어섰습니다. 다른 ATM기를 사용해 주세요.\n");
        sum += cash_in[i]; // (원본 코드[cite: 1535]는 루프 밖에 있으나, 입금 한도[cite: 75] 검사를 위해 루프 안으로 이동하는 것이 논리적으로 맞습니다. 여기서는 원본 위치를 따릅니다.)
    }
    // (sum += cash_in[i] 원본 위치 [cite: 1535])
    if (sum > 50) throw Text("Error Occured while Deposit: ATM can only accept 50 per transaction!\n", "현금 투입 중 오류가 발생했습니다: 한 번의 거래에서 최대 50장의 현금만 투입 가능합니다!\n");
    for (int i = 0; i < 4; i++) cash[i] += cash_in[i];
    // (총액 업데이트)
    this->total_cash += (cash_in[0] * 1000) + (cash_in[1] * 5000) + (cash_in[2] * 10000) + (cash_in[3] * 50000);
}

bool ATM::withdrawal(long long fund) {
    // Greedy하게 가장 가격이 높은 지폐부터 처리
    vector<long long> nums{ 1000, 5000, 10000, 50000 };
    vector<long long> amount(4);
    long long temp_fund = fund; // (원본 변수 수정을 피하기 위해 임시 변수 사용)
    for (int i = 3; i >= 0; i--) {
        // amount[i]: i번 지폐를 꺼낼 갯수
        // cash[i] 이하이면서 fund / nums[i]
        amount[i] = min(cash[i], temp_fund / nums[i]);
        temp_fund -= amount[i] * nums[i];
    }
    // fund가 0이 안되면 출금 불가능:
    if (temp_fund != 0) return false;
    for (int i = 0; i <= 3; i++) cash[i] -= amount[i];
    this->total_cash -= fund; // (총액 업데이트)
    return true;
}

vector<long long>& ATM::getCash() { return cash; }
long long ATM::getTotalCash() { 
    // ( getTotalCash는 매번 다시 계산하는 것이 아니라면,
    //   deposit/withdrawal에서 total_cash를 정확히 관리해야 합니다. )
    return this->total_cash;
}