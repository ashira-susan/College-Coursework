#pragma once
#include "parking/Money.hpp"

namespace parking {

// Invariant: the balance is never negative.
class Wallet {
public:
    explicit Wallet(Money opening);
    Money balance() const { return balance_; }
    void topUp(Money amount);
    // True if at least the minimum balance would remain after the fee.
    bool canPay(Money fee) const;
    // Deducts only when canPay(fee); otherwise changes nothing.
    bool deduct(Money fee);
    bool tryPay(Money fee) { return deduct(fee); }  // name used by ExitGate

private:
    Money balance_;
};

}  // namespace parking
