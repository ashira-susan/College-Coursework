#ifndef CAFETERIA_TYPES_HPP
#define CAFETERIA_TYPES_HPP

#include <array>
#include <cstddef>
#include <string>
#include <vector>

namespace cafeteria {

inline constexpr std::size_t kCounterItemLimit = 5;
inline constexpr std::size_t kPreorderItemLimit = 20;
inline constexpr int kDefaultGstPercent = 5;
inline constexpr int kStudentDiscountPercent = 10;  // assumed
inline constexpr int kComboDiscountPercent = 15;    // assumed
inline constexpr long long kMaxPricePaise = 1000000;  // Rs 10,000

inline constexpr long long kMaxSubtotalPaise =
    kMaxPricePaise * static_cast<long long>(kPreorderItemLimit);

struct Item {
    std::string name;
    long long pricePaise;
};

enum class Channel { Counter, Preorder };
// One value at a time, so two discounts can never be combined.
enum class Discount { None, Student, Combo };
enum class Block { A, B, C };

class Order {
public:
    explicit Order(Channel channel = Channel::Counter)
        : limit_(channel == Channel::Counter ? kCounterItemLimit
                                             : kPreorderItemLimit) {
        items_.reserve(limit_);  // adding never moves earlier items
    }
    bool add(const Item& item);
    std::size_t size() const { return items_.size(); }
    const Item& item(std::size_t i) const { return items_.at(i); }  // checked
    long long subtotalPaise() const;

private:
    std::size_t limit_;
    std::vector<Item> items_;
};

// Token numbers for each block; only nextToken() can change them.
class TokenRegister {
public:
    int issue(Block block, int day);  // day as yyyymmdd

private:
    struct Series {
        int day = 0;
        int last = 0;
    };
    std::array<Series, 3> series_{};
};

}  // namespace cafeteria
#endif  // CAFETERIA_TYPES_HPP
