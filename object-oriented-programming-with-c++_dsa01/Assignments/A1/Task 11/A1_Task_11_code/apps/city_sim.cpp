// Pushes a day's sessions through the fee logic and checks the total
// against a separate integer calculation.
#include <chrono>
#include <iostream>
#include <random>
#include <sys/resource.h>
#include <vector>
#include "parking/ExitGate.hpp"

using namespace parking;

int main() {
    const ExitGate gate(FeeCalculator::original());
    std::cout << "sizeof: ParkingSession " << sizeof(ParkingSession)
              << ", Wallet " << sizeof(Wallet) << ", Money " << sizeof(Money)
              << '\n';
    for (int n : {2000, 100000, 1500000}) {
        std::mt19937 rng(2026);
        std::vector<ParkingSession> day;
        day.reserve(n);
        long long expected = 0;
        for (int i = 0; i < n; ++i) {
            const int type = rng() % 3, minute = rng() % 1440;
            const int stay = 1 + rng() % 600;
            day.emplace_back(static_cast<VehicleType>(type), minute, stay);
            const long long rate[] = {1500, 3000, 6000};
            long long fee = rate[type] * ((stay + 59) / 60);
            const int h = minute / 60;
            if (h == 9 || h == 10 || (h >= 18 && h <= 20)) fee += fee / 4;
            expected += fee;
        }
        DailyLedger ledger;
        const auto a = std::chrono::steady_clock::now();
        for (const auto& s : day) {
            Wallet w(Money::fromRupees(2000));
            gate.process(s, w, ledger);
        }
        const auto b = std::chrono::steady_clock::now();
        std::cout << "n " << n << ": total " << ledger.total().str()
                  << ", sessions " << ledger.sessions() << ", "
                  << (ledger.total().paise() == expected ? "MATCH" : "MISMATCH")
                  << ", "
                  << std::chrono::duration<double, std::milli>(b - a).count()
                  << " ms\n";
    }
    rusage u{};
    getrusage(RUSAGE_SELF, &u);
    std::cout << "peak memory " << u.ru_maxrss / 1024 << " MB\n";
}
