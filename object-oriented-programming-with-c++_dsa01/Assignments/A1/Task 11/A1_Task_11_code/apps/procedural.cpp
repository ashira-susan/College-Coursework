#include <iostream>
#include "procedural/ProceduralWallet.hpp"

using namespace parking;

static void visit(long long& balance, long long rate, int hour, int minutes) {
    const long long fee = procedural::calculateFee(rate, hour, minutes);
    const bool ok = procedural::deduct(balance, fee);
    std::cout << (ok ? "EXIT OK " : "BLOCKED ") << "fee "
              << Money::fromPaise(fee).str() << ", balance "
              << Money::fromPaise(balance).str() << '\n';
}

int main() {
    long long balance = 25000;  // paise
    visit(balance, tariff::kCarPerHour.paise(), 9, 135);
    visit(balance, tariff::kBusPerHour.paise(), 11, 60);
    visit(balance, tariff::kTwoWheelerPerHour.paise(), 18, 61);

    balance -= 20000;  // the flaw: any code can skip the rule
    std::cout << "after direct write: " << Money::fromPaise(balance).str() << '\n';
}
