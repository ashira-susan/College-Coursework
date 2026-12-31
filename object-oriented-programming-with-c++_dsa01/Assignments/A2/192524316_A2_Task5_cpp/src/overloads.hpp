#ifndef OVERLOADS_HPP
#define OVERLOADS_HPP

namespace alt {

long long bill(long long basePaise);
long long bill(long long basePaise, int gstPercent);
long long bill(long long basePaise, int gstPercent, int discountPercent);

}  // namespace alt
#endif
