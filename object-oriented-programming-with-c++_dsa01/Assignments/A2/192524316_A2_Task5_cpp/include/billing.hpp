#ifndef BILLING_HPP
#define BILLING_HPP

namespace cafe {

inline constexpr int kDefaultGstPercent{5};

// Defaults are written here, once, and not in the definition.
long long bill(long long basePaise, int gstPercent = kDefaultGstPercent,
               int discountPercent = 0);

// Names the call that the defaults cannot express.
long long billWithDiscount(long long basePaise, int discountPercent);

}  // namespace cafe
#endif
