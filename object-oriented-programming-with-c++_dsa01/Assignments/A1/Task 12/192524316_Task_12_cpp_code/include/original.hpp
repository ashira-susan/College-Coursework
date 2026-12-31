// Baseline design BEFORE the changed requirement.
#ifndef ORIGINAL_HPP
#define ORIGINAL_HPP

#include <stdexcept>

namespace original {

enum class Vehicle { TwoWheeler, Car, Bus };

inline long long fee(Vehicle v, long long hours, bool peak)
{
    long long rate{0};
    switch (v) {
        case Vehicle::TwoWheeler: rate = 1500; break;
        case Vehicle::Car:        rate = 3000; break;
        case Vehicle::Bus:        rate = 6000; break;
    }
    if (rate == 0) throw std::invalid_argument{"unknown vehicle"};
    const long long base{rate * hours};
    return peak ? base + base * 25 / 100 : base;
}

class Wallet {
public:
    explicit Wallet(long long paise) : balance_{paise} {}
    bool pay(long long charge)
    {
        if (charge < 0 || balance_ - charge < 10000) return false;
        balance_ -= charge;
        return true;
    }
    long long balance() const { return balance_; }

private:
    long long balance_;
};

}  // namespace original
#endif
