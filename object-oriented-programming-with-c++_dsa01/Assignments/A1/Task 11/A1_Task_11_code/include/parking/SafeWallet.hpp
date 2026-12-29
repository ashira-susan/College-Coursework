#pragma once
#include <mutex>
#include "parking/Wallet.hpp"

namespace parking {

// One lock per wallet: the check and the deduction happen as one step.
// This protects threads in one process only, not separate gate computers.
class SafeWallet {
public:
    explicit SafeWallet(Money opening) : wallet_(opening) {}
    bool tryPay(Money fee) {
        const std::lock_guard<std::mutex> lock(mutex_);
        return wallet_.tryPay(fee);
    }
    Money balance() const {
        const std::lock_guard<std::mutex> lock(mutex_);
        return wallet_.balance();
    }

private:
    Wallet wallet_;
    mutable std::mutex mutex_;
};

}  // namespace parking
