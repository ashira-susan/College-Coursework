#ifndef ORDER_HPP
#define ORDER_HPP

#include "menu_item.hpp"

#include <array>
#include <iosfwd>
#include <optional>

namespace cafe {

class Order {
public:
    static constexpr int kMaxItems{5};
    static constexpr int kGstPercent{5};

    explicit Order(int token);

    bool addItem(const MenuItem& item);      // false when the order is full
    long long total() const;                 // before GST, in paise
    long long gst() const;
    void print(std::ostream& out) const;

    int token() const { return token_; }
    int count() const { return count_; }
    const MenuItem& item(int index) const;   // checked, read only
    bool costsMoreThan(const Order& other) const { return total() > other.total(); }

private:
    int token_;
    int count_{0};
    std::array<std::optional<MenuItem>, kMaxItems> items_{};
};

}  // namespace cafe
#endif
