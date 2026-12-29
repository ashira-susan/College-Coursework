// Task 2: the same rates written as macros and as typed constants.
#include <iostream>
#include "parking/Tariff.hpp"

#define BASE_PAISE 3000
#define EXTRA_PAISE 750
#define PEAK_PAISE_BAD BASE_PAISE + EXTRA_PAISE   // no parentheses
#define RATE_RUPEES_TYPO 30.75                    // wrong value, no type

namespace typed {
inline constexpr int kBasePaise = 3000;
inline constexpr int kExtraPaise = 750;
inline constexpr int kPeakPaise = kBasePaise + kExtraPaise;
}

// Kept separate so their assembly can be compared.
int twoHoursMacro() { return (BASE_PAISE + EXTRA_PAISE) * 2; }
int twoHoursTyped() { return typed::kPeakPaise * 2; }

int main() {
    const int rate = RATE_RUPEES_TYPO;            // silently becomes 30
    std::cout << "two peak hours, macro    " << PEAK_PAISE_BAD * 2 << '\n'
              << "two peak hours, constexpr " << typed::kPeakPaise * 2 << '\n'
              << "macro typo stored in int  " << rate << '\n';
}
