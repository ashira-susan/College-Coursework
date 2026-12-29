#pragma once
#include <optional>
#include <string_view>
#include "parking/Tariff.hpp"

// Strict text parsing: the whole field must be valid, or nothing is returned.
namespace parking::input {

std::optional<VehicleType> parseVehicle(std::string_view text);
std::optional<int> parseHour(std::string_view text);      // 0..23
std::optional<int> parseMinute(std::string_view text);    // 0..59
std::optional<int> parseDuration(std::string_view text);  // minutes, >= 1
// Rupees with at most two decimals, e.g. "150" or "150.50"; must be > 0.
std::optional<Money> parseAmount(std::string_view text);

}  // namespace parking::input
