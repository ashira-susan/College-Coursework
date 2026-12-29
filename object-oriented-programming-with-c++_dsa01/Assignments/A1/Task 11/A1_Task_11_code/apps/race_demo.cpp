// Two gates charge one wallet. Build with ThreadSanitizer; -DSAFE uses a lock.
#include <iostream>
#include <thread>
#include "parking/SafeWallet.hpp"

using namespace parking;

int main() {
#ifdef SAFE
    SafeWallet wallet(Money::fromRupees(1000000));
#else
    Wallet wallet(Money::fromRupees(1000000));
#endif
    auto gate = [&wallet] {
        for (int i = 0; i < 10000; ++i) wallet.tryPay(Money::fromRupees(15));
    };
    std::thread a(gate), b(gate);
    a.join();
    b.join();
    std::cout << "expected Rs 700000.00, got " << wallet.balance().str() << '\n';
}
