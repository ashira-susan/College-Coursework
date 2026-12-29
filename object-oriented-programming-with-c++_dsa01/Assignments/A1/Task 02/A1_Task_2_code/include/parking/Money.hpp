#pragma once
#include <string>
#include <type_traits>

namespace parking {

// An amount of money held as a whole number of paise, so arithmetic is exact.
class Money {
public:
    constexpr Money() = default;
    static constexpr Money fromPaise(long long p) { return Money(p); }
    static constexpr Money fromRupees(long long r) { return Money(r * 100); }


    // Floating-point arguments are rejected instead of being truncated.
    template <typename T, std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
    static Money fromPaise(T) = delete;
    template <typename T, std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
    static Money fromRupees(T) = delete;

    constexpr long long paise() const { return paise_; }

    Money operator+(Money o) const;          // throws std::overflow_error
    Money operator-(Money o) const;          // throws std::overflow_error
    Money times(long long n) const;          // throws std::overflow_error
    Money percent(int pct) const;            // nearest paisa, half rounds up

    bool operator==(Money o) const { return paise_ == o.paise_; }
    bool operator!=(Money o) const { return paise_ != o.paise_; }
    bool operator<(Money o) const { return paise_ < o.paise_; }
    bool operator>=(Money o) const { return paise_ >= o.paise_; }

    std::string str() const;                 // e.g. "Rs 37.50"

private:
    constexpr explicit Money(long long p) : paise_(p) {}
    long long paise_ = 0;
};

}  // namespace parking
