#ifndef CAFETERIA_ARRAY_ORDER_HPP
#define CAFETERIA_ARRAY_ORDER_HPP

#include <cstddef>
#include <stdexcept>

#include "cafeteria/types.hpp"

namespace cafeteria::arrays {

enum class AddResult { Added, Full, NegativePrice, PriceTooHigh };

inline const char* describe(AddResult r) {
    switch (r) {
        case AddResult::Added:         return "added";
        case AddResult::Full:          return "rejected: order is full";
        case AddResult::NegativePrice: return "rejected: negative price";
        case AddResult::PriceTooHigh:  return "rejected: price too high";
    }
    return "unknown";
}

// Prices-only order held in a built-in array member.
template <std::size_t Capacity>
class Order {
    static_assert(Capacity > 0, "capacity must be positive");
public:
    static constexpr std::size_t capacity() { return Capacity; }

    [[nodiscard]] AddResult addItem(long long pricePaise) {
        if (pricePaise < 0) return AddResult::NegativePrice;
        if (pricePaise > kMaxPricePaise) return AddResult::PriceTooHigh;
        if (count_ == Capacity) return AddResult::Full;
        prices_[count_++] = pricePaise;
        return AddResult::Added;
    }

    std::size_t size() const { return count_; }

    long long price(std::size_t i) const {
        if (i >= count_) throw std::out_of_range("no item at that position");
        return prices_[i];
    }

    long long subtotalPaise() const {
        long long sum = 0;
        for (std::size_t i = 0; i < count_; ++i) sum += prices_[i];
        return sum;
    }

private:
    long long prices_[Capacity]{};
    std::size_t count_ = 0;
};

using CounterOrder  = Order<kCounterItemLimit>;
using PreorderOrder = Order<kPreorderItemLimit>;

}  // namespace cafeteria::arrays

#endif
