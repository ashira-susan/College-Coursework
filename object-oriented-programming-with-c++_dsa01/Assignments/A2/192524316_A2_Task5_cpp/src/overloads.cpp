#include "overloads.hpp"

namespace alt {

// The rule lives in one place; the other two overloads forward to it.
long long bill(long long basePaise, int gstPercent, int discountPercent)
{
    const long long net{basePaise - (basePaise * discountPercent + 50) / 100};
    return net + (net * gstPercent + 50) / 100;
}

long long bill(long long basePaise, int gstPercent)
{
    return bill(basePaise, gstPercent, 0);
}

long long bill(long long basePaise) { return bill(basePaise, 5, 0); }

}  // namespace alt
