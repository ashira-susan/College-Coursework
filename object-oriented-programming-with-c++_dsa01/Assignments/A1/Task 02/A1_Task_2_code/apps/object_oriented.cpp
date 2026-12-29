#include <iostream>
#include "parking/FeeCalculator.hpp"
#include "parking/Wallet.hpp"

using namespace parking;

static void visit(Wallet& wallet, const FeeCalculator& calc,
                  const ParkingSession& s) {
    const Money fee = calc.fee(s);
    const bool ok = wallet.deduct(fee);
    std::cout << (ok ? "EXIT OK " : "BLOCKED ") << "fee " << fee.str()
              << ", balance " << wallet.balance().str() << '\n';
}

int main() {
    const FeeCalculator calc = FeeCalculator::original();
    Wallet wallet(Money::fromRupees(250));
    visit(wallet, calc, {VehicleType::Car, 9 * 60, 135});
    visit(wallet, calc, {VehicleType::Bus, 11 * 60, 60});
    visit(wallet, calc, {VehicleType::TwoWheeler, 18 * 60, 61});
#ifdef TRY_DIRECT_WRITE
    wallet.balance_ = Money::fromPaise(-1);  // must not compile
#endif
}
