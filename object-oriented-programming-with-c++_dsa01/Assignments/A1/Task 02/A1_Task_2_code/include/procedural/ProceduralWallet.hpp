#pragma once
#include "parking/Expressions.hpp"

// Task 7, procedural style: plain variables passed to free functions.
// Rates and limits still come from the single tariff table.
namespace procedural {

inline long long calculateFee(long long ratePaise, int entryHour, int minutes) {
    const long long base = ratePaise * parking::expr::billableHours(minutes);
    return parking::expr::surchargedPaise(base,
                                          parking::expr::isPeakHour(entryHour));
}

inline bool canPay(long long balancePaise, long long feePaise) {
    return feePaise >= 0 &&
           balancePaise >= feePaise + parking::tariff::kMinimumBalance.paise();
}

inline bool deduct(long long& balancePaise, long long feePaise) {
    if (!canPay(balancePaise, feePaise)) return false;
    balancePaise -= feePaise;
    return true;
}

}  // namespace procedural
