#include "billing.hpp"

#include <stdexcept>

namespace cafe {
namespace {
// Percentage of an amount in paise, rounded half up.
long long percentOf(long long paise, int percent)
{
    return (paise * percent + 50) / 100;
}
}  // namespace

long long bill(long long basePaise, int gstPercent, int discountPercent)
{
    if (basePaise < 0 || gstPercent < 0 || gstPercent > 100 ||
        discountPercent < 0 || discountPercent > 100) {
        throw std::invalid_argument{"bad bill argument"};
    }
    const long long net{basePaise - percentOf(basePaise, discountPercent)};
    return net + percentOf(net, gstPercent);
}

long long billWithDiscount(long long basePaise, int discountPercent)
{
    return bill(basePaise, kDefaultGstPercent, discountPercent);
}

}  // namespace cafe
