// Worked examples run on the ORIGINAL design.
#include "original.hpp"

#include <iostream>

int main()
{
    using original::Vehicle;
    std::cout << "E1 car 3 h Saturday noon : " << original::fee(Vehicle::Car, 3, false) << '\n';
    std::cout << "E2 car 3 h Saturday 9 AM : " << original::fee(Vehicle::Car, 3, true) << '\n';
    const long long f{original::fee(Vehicle::Car, 5, false)};
    original::Wallet holder{20000};
    std::cout << "E3 permit holder, 5 h    : " << f << "  exit? " << std::boolalpha
              << holder.pay(f) << '\n';
    original::Wallet low{5000};
    std::cout << "E4 zero fee, wallet 5000 : exit? " << low.pay(0) << '\n';
    try {
        original::fee(static_cast<Vehicle>(3), 2, false);
    } catch (const std::invalid_argument& e) {
        std::cout << "E5 electric vehicle      : " << e.what() << '\n';
    }
    std::cout << "E6 25% then 15% off      : " << 9000 * 1.25 * 0.85 << '\n';
}
