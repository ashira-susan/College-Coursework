// Task 2: build with exactly one -DTRY_n; each line must be rejected.
#include "parking/Tariff.hpp"

int main() {
#if defined(TRY_1)
    int x = parking::VehicleType::Car;          // enum class to int
    return x;
#elif defined(TRY_2)
    parking::VehicleType t = 99;                // int to enum class
    return 0;
#elif defined(TRY_3)
    constexpr double typo = 30.75;
    constexpr long long rupees{typo};           // narrowing
    return rupees;
#elif defined(TRY_4)
    parking::tariff::kMinimumBalance = {};      // changing a constant
    return 0;
#elif defined(TRY_5)
    auto m = parking::Money::fromRupees(30.75); // floating-point money
    return static_cast<int>(m.paise());
#else
    return 0;
#endif
}
