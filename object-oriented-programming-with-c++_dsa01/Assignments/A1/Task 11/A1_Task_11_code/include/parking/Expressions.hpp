#pragma once
#include <array>
#include "parking/Tariff.hpp"

// The three Task 5 expressions. The peak and round-up rules are used by
// ParkingSession. The class design applies the surcharge through
// Money::percent; the tests check that both forms agree.
namespace parking::expr {

constexpr bool isPeakHour(int h) {
    return (h >= tariff::kMorningStart && h < tariff::kMorningEnd) ||
           (h >= tariff::kEveningStart && h < tariff::kEveningEnd);
}

// Round up to whole hours. Precondition: minutes > 0.
constexpr int billableHours(int minutes) {
    return minutes / tariff::kMinutesPerHour +
           (minutes % tariff::kMinutesPerHour != 0 ? 1 : 0);
}

// Fee in paise after surcharge: multiply before divide, half a paisa up.
constexpr long long surchargedPaise(long long base, bool peak) {
    return base += peak ? (base * tariff::kPeakSurchargePercent + 50) / 100 : 0;
}

// Alternative design: a 24-entry table generated from the same rule.
constexpr std::array<bool, tariff::kHoursPerDay> makePeakTable() {
    std::array<bool, tariff::kHoursPerDay> table{};
    for (int h = 0; h < tariff::kHoursPerDay; ++h) table[h] = isPeakHour(h);
    return table;
}
inline constexpr auto kPeakTable = makePeakTable();

// Compile-time proof of the boundaries.
static_assert(!isPeakHour(8) && isPeakHour(9) && isPeakHour(10) && !isPeakHour(11));
static_assert(!isPeakHour(17) && isPeakHour(18) && isPeakHour(20) && !isPeakHour(21));
static_assert(billableHours(60) == 1 && billableHours(61) == 2);
static_assert(surchargedPaise(1500, true) == 1875);
static_assert(surchargedPaise(1500, false) == 1500);

}  // namespace parking::expr
