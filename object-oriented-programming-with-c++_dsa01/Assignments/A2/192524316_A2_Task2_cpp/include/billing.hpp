#ifndef BILLING_HPP
#define BILLING_HPP

namespace cafe {

inline constexpr int kMaxItems{5};
inline constexpr int kDefaultGstPercent{5};

struct Item {
    char name[24];
    long long pricePaise;
    int quantity;
};

struct Order {
    int token;
    int itemCount;
    Item items[kMaxItems];
    long long billPaise;       // stored bill, GST included
};

struct Coupon { int percent; };

long long withGst(long long subtotalPaise, int gstPercent = kDefaultGstPercent);

// Three versions of the same discount.
void discountByValue(Order order, int percent);       // changes only a copy
void discountByReference(Order& order, int percent);
void discountByPointer(Order* order, int percent);    // nullptr is ignored

// Recommended interface: returns the new amount and changes nothing.
[[nodiscard]] long long discounted(long long bill, int percent);

// The coupon is optional, so a pointer that may be null.
[[nodiscard]] long long payable(const Order& order, const Coupon* coupon = nullptr);

}  // namespace cafe
#endif
