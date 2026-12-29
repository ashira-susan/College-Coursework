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

bool Wallet::canPay(Money fee) const {
    if (fee < Money{}) throw std::invalid_argument("fee cannot be negative");
    return balance_ >= fee + tariff::kMinimumBalance;
}

bool Wallet::deduct(Money fee) {
    if (!canPay(fee)) return false;  // no change
    balance_ = balance_ - fee;
    return true;
}

}  // namespace parking
