#include "parking/Money.hpp"
#include <stdexcept>

namespace parking {

Money Money::operator+(Money o) const {
    long long r = 0;
    if (__builtin_add_overflow(paise_, o.paise_, &r))
        throw std::overflow_error("Money addition overflow");
    return Money(r);
}

Money Money::operator-(Money o) const {
    long long r = 0;
    if (__builtin_sub_overflow(paise_, o.paise_, &r))
        throw std::overflow_error("Money subtraction overflow");
    return Money(r);
}

Money Money::times(long long n) const {
    long long r = 0;
    if (__builtin_mul_overflow(paise_, n, &r))
        throw std::overflow_error("Money multiplication overflow");
    return Money(r);
}

Money Money::percent(int pct) const {
    if (paise_ < 0 || pct < 0)
        throw std::invalid_argument("percent() needs non-negative values");
    const Money scaled = times(pct);
    return Money(scaled.paise_ / 100 + (scaled.paise_ % 100 >= 50 ? 1 : 0));
}

std::string Money::str() const {
    const long long r = paise_ / 100;
    const long long p = paise_ % 100;
    const long long ar = r < 0 ? -r : r;
    const long long ap = p < 0 ? -p : p;
    return std::string("Rs ") + (paise_ < 0 ? "-" : "") + std::to_string(ar) +
           (ap < 10 ? ".0" : ".") + std::to_string(ap);
}

}  // namespace parking
