#pragma once
#include <array>
#include <istream>
#include <map>
#include <string>
#include "parking/Tariff.hpp"

namespace parking {

// Hourly rates indexed by VehicleType.
using RateCard = std::array<Money, 3>;

constexpr RateCard defaultRates() {
    return {tariff::kTwoWheelerPerHour, tariff::kCarPerHour,
            tariff::kBusPerHour};
}

namespace config {
inline constexpr long long kMaxRatePaise = 100000;  // Rs 1,000: typo guard

// Reads "name=rupees" lines. Blank lines and lines starting '#' are ignored.
// Throws std::runtime_error on the first bad line; nothing is half-loaded.
std::map<std::string, Money> parseRates(std::istream& in);

// Requires exactly two-wheeler, car and bus.
RateCard loadRateCard(std::istream& in);
}  // namespace config
}  // namespace parking
