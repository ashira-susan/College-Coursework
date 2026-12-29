#include "parking/InputParser.hpp"
#include <charconv>
#include <climits>

namespace parking::input {
namespace {

// Digits only: no sign, no spaces, no trailing characters, no overflow.
std::optional<long long> digits(std::string_view t) {
    if (t.empty() || t.front() == '-') return std::nullopt;
    long long value = 0;
    const char* end = t.data() + t.size();
    const auto result = std::from_chars(t.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end) return std::nullopt;
    return value;
}

std::optional<int> inRange(std::string_view t, int low, int high) {
    const auto v = digits(t);
    if (!v || *v < low || *v > high) return std::nullopt;
    return static_cast<int>(*v);
}

}  // namespace

std::optional<VehicleType> parseVehicle(std::string_view t) {
    if (t == "two-wheeler") return VehicleType::TwoWheeler;
    if (t == "car") return VehicleType::Car;
    if (t == "bus") return VehicleType::Bus;
    return std::nullopt;
}

std::optional<int> parseHour(std::string_view t) { return inRange(t, 0, 23); }
std::optional<int> parseMinute(std::string_view t) { return inRange(t, 0, 59); }
std::optional<int> parseDuration(std::string_view t) {
    return inRange(t, 1, INT_MAX);
}

std::optional<Money> parseAmount(std::string_view t) {
    const auto dot = t.find('.');
    const auto rupees = digits(t.substr(0, dot));
    if (!rupees || *rupees > LLONG_MAX / 100 - 1) return std::nullopt;
    long long paise = 0;
    if (dot != std::string_view::npos) {
        const std::string_view frac = t.substr(dot + 1);
        const auto f = digits(frac);
        if (!f || frac.size() > 2) return std::nullopt;
        paise = frac.size() == 1 ? *f * 10 : *f;
    }
    const long long total = *rupees * 100 + paise;
    if (total == 0) return std::nullopt;
    return Money::fromPaise(total);
}

}  // namespace parking::input
