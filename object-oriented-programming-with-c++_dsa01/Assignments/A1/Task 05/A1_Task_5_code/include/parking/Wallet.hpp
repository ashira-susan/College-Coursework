#pragma once
#include "parking/Money.hpp"

namespace parking {

// Invariant: the balance is never negative.
class Wallet {
public:
    explicit Wallet(Money opening);
    Money balance() const { return balance_; }
    void topUp(Money amount);
    // Deducts only if at least the minimum balance remains afterwards.
    bool tryPay(Money fee);

private:
    Money balance_;
};

}  // namespace parking
