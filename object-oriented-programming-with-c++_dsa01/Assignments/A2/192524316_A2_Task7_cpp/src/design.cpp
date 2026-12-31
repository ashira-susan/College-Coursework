// Design Challenge: per-order item limit and at most one discount.
#include "menu_item.hpp"

#include <iostream>
#include <utility>
#include <vector>

enum class Channel { Counter, MobilePreOrder };
enum class Discount { None, Student, Combo };

class FlexibleOrder {
public:
    FlexibleOrder(int token, Channel channel)
        : token_{token}, limit_{channel == Channel::Counter ? 5u : 20u} {}

    bool addItem(const cafe::MenuItem& m)
    {
        if (items_.size() >= limit_) return false;
        items_.push_back(m);
        return true;
    }
    // One field, so two discounts can never be held together.
    void applyDiscount(Discount kind, int percent)
    {
        if (percent > percent_ && percent <= 100) {   // keep the larger one
            kind_ = kind;
            percent_ = percent;
        }
    }
    long long net() const
    {
        long long sum{0};
        for (const auto& m : items_) sum += m.pricePaise();
        return sum - (sum * percent_ + 50) / 100;
    }
    std::size_t count() const { return items_.size(); }

private:
    int token_;
    std::size_t limit_;
    std::vector<cafe::MenuItem> items_;
    Discount kind_{Discount::None};
    int percent_{0};
};

int main()
{
    const cafe::MenuItem idli{"Idli", 1000};
    FlexibleOrder counter{1, Channel::Counter};
    FlexibleOrder mobile{2, Channel::MobilePreOrder};
    for (int i{0}; i < 25; ++i) {
        counter.addItem(idli);
        mobile.addItem(idli);
    }
    std::cout << "counter items " << counter.count() << ", mobile items " << mobile.count() << '\n';
    mobile.applyDiscount(Discount::Student, 10);
    std::cout << "student " << mobile.net() << '\n';
    mobile.applyDiscount(Discount::Combo, 15);
    std::cout << "combo replaces student " << mobile.net() << '\n';
}
