#include "billing.hpp"

#include <stdexcept>

namespace cafe {
namespace {
// Percentage of a non-negative amount, rounded half up to a whole paisa.
long long percentOf(long long amount, int percent)
{
    if (amount < 0 || percent < 0 || percent > 100) {
        throw std::invalid_argument{"bad amount or percent"};
    }
    return (amount * percent + 50) / 100;
}
}  // namespace

long long withGst(long long subtotalPaise, int gstPercent)
{
    return subtotalPaise + percentOf(subtotalPaise, gstPercent);
}

long long discounted(long long bill, int percent)
{
    return bill - percentOf(bill, percent);
}

void discountByValue(Order order, int percent)
{
    order.billPaise = discounted(order.billPaise, percent);
}

void discountByReference(Order& order, int percent)
{
    order.billPaise = discounted(order.billPaise, percent);
}

void discountByPointer(Order* order, int percent)
{
    if (order == nullptr) return;
    order->billPaise = discounted(order->billPaise, percent);
}

long long payable(const Order& order, const Coupon* coupon)
{
    return coupon ? discounted(order.billPaise, coupon->percent) : order.billPaise;
}

}  // namespace cafe
