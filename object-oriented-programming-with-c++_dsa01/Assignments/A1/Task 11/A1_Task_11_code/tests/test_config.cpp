#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include "parking/FeeCalculator.hpp"

using namespace parking;

int main() {
    int passed = 0, failed = 0;
    auto check = [&](bool ok) { ok ? ++passed : ++failed; };
    auto rejected = [](const char* text) {
        std::istringstream in(text);
        try { config::loadRateCard(in); }
        catch (const std::runtime_error&) { return true; }
        return false;
    };

    std::ifstream file("config/rates.cfg");
    check(file.is_open());
    check(config::loadRateCard(file) == defaultRates());

    check(rejected(""));                                          // empty
    check(rejected("two-wheeler=15\ncar=30\n"));                  // missing
    check(rejected("two-wheeler=15\ncar=30\nbus=60\nvan=40\n"));  // extra
    check(rejected("two-wheeler=15\ncar=30\ncar=35\nbus=60\n"));  // duplicate
    check(rejected("two-wheeler=15\ncar=-30\nbus=60\n"));         // negative
    check(rejected("two-wheeler=15\ncar=0\nbus=60\n"));           // zero
    check(rejected("two-wheeler=15\ncar=3O\nbus=60\n"));          // letter O
    check(rejected("two-wheeler=15\ncar=30.005\nbus=60\n"));      // sub-paisa
    check(rejected("two-wheeler=15\ncar=3000\nbus=60\n"));        // over limit
    check(rejected("two-wheeler=15\ncar 30\nbus=60\n"));          // no '='

    // A revision takes effect without recompiling.
    std::istringstream revised("two-wheeler=15\ncar=35\nbus=60\n");
    const auto calc = FeeCalculator::original(config::loadRateCard(revised));
    check(calc.fee({VehicleType::Car, 540, 135}).paise() == 13125);
    check(FeeCalculator::original().fee({VehicleType::Car, 540, 135}).paise() == 11250);

    std::cout << passed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
