#include "parking/Wallet.hpp"
#include <stdexcept>
#include "parking/Tariff.hpp"

namespace parking {

Wallet::Wallet(Money opening) : balance_(opening) {
    if (opening < Money{})
        throw std::invalid_argument("opening balance cannot be negative");
}

void Wallet::topUp(Money amount) {
    if (amount.paise() <= 0)
        throw std::invalid_argument("top-up must be positive");
    balance_ = balance_ + amount;
}

bool Wallet::tryPay(Money fee) {
    if (fee < Money{}) throw std::invalid_argument("fee cannot be negative");
    if (balance_ < fee + tariff::kMinimumBalance) return false;  // no change
    balance_ = balance_ - fee;
    return true;
}

}  // namespace parking
