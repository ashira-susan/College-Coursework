// The procedural and object-oriented versions must agree.
#include <iostream>
#include <stdexcept>
#include "parking/Wallet.hpp"
#include "procedural/ProceduralWallet.hpp"

using namespace parking;

int main() {
    long long checks = 0, failed = 0;
    auto check = [&](bool ok) { ++checks; if (!ok) ++failed; };

    for (long long bal = 0; bal <= 30000; bal += 25)
        for (long long fee = 0; fee <= 22500; fee += 375) {
            long long plain = bal;
            Wallet w(Money::fromPaise(bal));
            const bool can = w.canPay(Money::fromPaise(fee));
            const bool a = procedural::deduct(plain, fee);
            const bool b = w.deduct(Money::fromPaise(fee));
            check(a == b && b == can);
            check(plain == w.balance().paise());
            check(w.balance().paise() >= 0);
            check(!b || w.balance() >= tariff::kMinimumBalance);
        }

    Wallet w(Money::fromRupees(200));
    bool threw = false;
    try { w.deduct(Money::fromPaise(-1)); }
    catch (const std::invalid_argument&) { threw = true; }
    check(threw && w.balance() == Money::fromRupees(200));

    std::cout << checks - failed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
