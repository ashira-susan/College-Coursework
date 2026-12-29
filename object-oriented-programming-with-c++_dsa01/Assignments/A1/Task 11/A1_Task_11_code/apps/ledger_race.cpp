// Two gates record fees. Default: one shared ledger (wrong).
// -DSAFE: one ledger per gate, merged after both finish.
#include <iostream>
#include <thread>
#include "parking/ExitGate.hpp"

using namespace parking;

static void gate(DailyLedger& ledger) {
    for (int i = 0; i < 100000; ++i) ledger.record(Money::fromRupees(15));
}

int main() {
    DailyLedger first;
#ifdef SAFE
    DailyLedger second;
#else
    DailyLedger& second = first;
#endif
    std::thread a(gate, std::ref(first)), b(gate, std::ref(second));
    a.join();
    b.join();
#ifdef SAFE
    first.merge(second);
#endif
    std::cout << "expected 200000 sessions, got " << first.sessions() << '\n';
}
