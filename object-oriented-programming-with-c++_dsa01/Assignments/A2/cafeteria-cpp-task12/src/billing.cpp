#include <ostream>
#include <stdexcept>
#include "cafeteria/cafeteria.hpp"

namespace cafeteria {
namespace {

// Percentage of a non-negative amount, half a paisa rounds up.
long long percentOf(long long paise, int percent) {
    return (paise * percent + 50) / 100;
}

int discountPercent(Discount d) {
    switch (d) {
        case Discount::None:    return 0;
        case Discount::Student: return kStudentDiscountPercent;
        case Discount::Combo:   return kComboDiscountPercent;
    }
    throw std::invalid_argument("unknown discount");
}

}  // namespace

// No default arguments here: they belong to the prototype.
long long billPaise(long long subtotalPaise, Discount discount, int gstPercent) {
    if (subtotalPaise < 0 || subtotalPaise > kMaxSubtotalPaise)
        throw std::invalid_argument("subtotal out of range");
    if (gstPercent < 0 || gstPercent > 100)
        throw std::invalid_argument("GST must be 0 to 100");
    const long long net =
        subtotalPaise - percentOf(subtotalPaise, discountPercent(discount));
    return net + percentOf(net, gstPercent);
}

long long bill(const Order& order, Discount discount, int gstPercent) {
    return billPaise(order.subtotalPaise(), discount, gstPercent);
}

std::string rupees(long long paise) {
    const long long p = paise % 100;
    return "Rs " + std::to_string(paise / 100) + (p < 10 ? ".0" : ".") +
           std::to_string(p);
}

void printBill(std::ostream& out, const Order& order, Discount discount,
               int gstPercent) {
    for (std::size_t i = 0; i < order.size(); ++i)
        out << order.item(i).name << "  " << rupees(order.item(i).pricePaise) << '\n';
    out << "Subtotal " << rupees(order.subtotalPaise()) << "\nPayable  "
        << rupees(bill(order, discount, gstPercent)) << '\n';
}

}  // namespace cafeteria
