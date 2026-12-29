#pragma once
#include "parking/Money.hpp"

namespace parking {

enum class VehicleType { TwoWheeler, Car, Bus };

// The single place where rates and limits are written.
namespace tariff {
inline constexpr Money kTwoWheelerPerHour = Money::fromRupees(15);
inline constexpr Money kCarPerHour = Money::fromRupees(30);
inline constexpr Money kBusPerHour = Money::fromRupees(60);
inline constexpr Money kMinimumBalance = Money::fromRupees(100);
inline constexpr int kPeakSurchargePercent = 25;

// Assumed values for the design challenge (not given in the specification).
inline constexpr int kElectricDiscountPercent = 20;
inline constexpr int kWeekendDiscountPercent = 10;

// Peak windows are half-open: [start, end).
inline constexpr int kMorningStart = 9, kMorningEnd = 11;
inline constexpr int kEveningStart = 18, kEveningEnd = 21;
}  // namespace tariff

constexpr Money hourlyRate(VehicleType type) {
    switch (type) {
        case VehicleType::TwoWheeler: return tariff::kTwoWheelerPerHour;
        case VehicleType::Car:        return tariff::kCarPerHour;
        case VehicleType::Bus:        return tariff::kBusPerHour;
    }
    return Money{};  // unreachable for valid enumerators
}

}  // namespace parking
