#ifndef CAFETERIA_CAFETERIA_HPP
#define CAFETERIA_CAFETERIA_HPP

#include <iosfwd>
#include <string>
#include <type_traits>
#include "cafeteria/types.hpp"

namespace cafeteria {

// Order module (src/order.cpp)
bool addItem(Order& order, const std::string& name, long long pricePaise);
const Item* priciest(const Order& order);       // nullptr if the order is empty
const Item* priciest(const Order&&) = delete;   // no pointer into a temporary
bool costlier(const Order& first, const Order& second);

// Billing module (src/billing.cpp). Defaults appear here only.
long long bill(const Order& order, Discount discount = Discount::None,
               int gstPercent = kDefaultGstPercent);
void printBill(std::ostream& out, const Order& order,
               Discount discount = Discount::None,
               int gstPercent = kDefaultGstPercent);
// A different NAME for amounts, so bill(250) cannot be mistaken for anything.
long long billPaise(long long subtotalPaise, Discount discount = Discount::None,
                    int gstPercent = kDefaultGstPercent);
// Rupees in floating point are refused at compile time.
template <typename T,
          std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
long long billPaise(T, Discount = Discount::None, int = 0) = delete;
std::string rupees(long long paise);

// Token module (src/tokens.cpp)
int nextToken(TokenRegister& tokens, Block block, int day);

}  // namespace cafeteria
#endif  // CAFETERIA_CAFETERIA_HPP
