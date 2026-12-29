#include <iostream>
#include "parking/ExitGate.hpp"

using namespace parking;

int main() {
    const ExitGate gate(FeeCalculator::original());
    DailyLedger ledger;
    Wallet wallet(Money::fromRupees(250));

    const ParkingSession visits[] = {
        {VehicleType::Car, 9 * 60 + 15, 135},   // 09:15, 2 h 15 min
        {VehicleType::Bus, 11 * 60, 60},        // 11:00, off-peak
        {VehicleType::TwoWheeler, 18 * 60, 61}  // 18:00, 1 h 1 min
    };
    for (const auto& v : visits) {
        const ExitResult r = gate.process(v, wallet, ledger);
        std::cout << (r.allowed ? "EXIT OK " : "BLOCKED ") << "fee "
                  << r.fee.str() << ", balance " << r.balanceAfter.str() << '\n';
    }
    std::cout << "Collected " << ledger.total().str() << " from "
              << ledger.sessions() << " sessions\n";
}
