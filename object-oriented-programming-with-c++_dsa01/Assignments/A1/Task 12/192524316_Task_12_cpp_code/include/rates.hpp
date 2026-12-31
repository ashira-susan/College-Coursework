#ifndef RATES_HPP
#define RATES_HPP

#include <iterator>

namespace parking {

using Paise = long long;

enum class Vehicle { TwoWheeler, Car, Bus, Electric, Count };

inline constexpr Paise kRatePerHour[]{1500, 3000, 6000, 2000};
static_assert(std::size(kRatePerHour) == static_cast<std::size_t>(Vehicle::Count),
              "every vehicle type needs exactly one rate");

inline constexpr int kPeakSurchargePercent{25};
inline constexpr int kWeekendDiscountPercent{15};
inline constexpr Paise kMinBalance{10000};

}  // namespace parking
#endif
