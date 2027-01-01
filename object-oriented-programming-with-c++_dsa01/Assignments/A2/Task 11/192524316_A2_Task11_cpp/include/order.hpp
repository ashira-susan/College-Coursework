#pragma once
#include <stdexcept>

namespace cafe {

enum class Discount { None, Student, Combo };

class Order {
public:
    static constexpr int kCounterLimit = 5;
    static constexpr int kPreorderLimit = 20;

    explicit Order(int limit = kCounterLimit) : limit_{limit} {}

    // Rejects a full order and a negative price; the order stays unchanged.
    bool add(long long paise)
    {
        if (items_ >= limit_ || paise < 0) return false;
        ++items_;
        subtotal_ += paise;
        return true;
    }

    // Only one discount is stored, so two can never be combined.
    void apply(Discount kind, int percent)
    {
        if (percent < 0 || percent > 100) throw std::invalid_argument("percent");
        if (kind == Discount::None || percent <= percent_) return;   // keep the larger
        kind_ = kind;
        percent_ = percent;
    }

    int items() const { return items_; }
    Discount discount() const { return kind_; }

    // Discount first, then 5% GST, each rounded half up.
    long long payable(int gstPercent = 5) const
    {
        const long long net = subtotal_ - (subtotal_ * percent_ + 50) / 100;
        return net + (net * gstPercent + 50) / 100;
    }

private:
    int limit_;
    int items_{0};
    long long subtotal_{0};
    Discount kind_{Discount::None};
    int percent_{0};
};

// Non-member, non-friend: they need only the public read-only interface.
inline bool costlier(const Order& a, const Order& b) { return a.payable() > b.payable(); }
inline long long combined(const Order& a, const Order& b) { return a.payable() + b.payable(); }

}  // namespace cafe
