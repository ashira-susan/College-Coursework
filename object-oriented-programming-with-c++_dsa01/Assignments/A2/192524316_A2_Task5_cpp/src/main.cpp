#include "billing.hpp"

#include <iostream>

int main()
{
    using cafe::bill;
    std::cout << bill(10000) << ' ' << bill(10000, 12) << ' '
              << bill(10000, 5, 10) << '\n';

    // Intended: 10% discount with the standard GST.
    std::cout << "bill(10000, 10)             = " << bill(10000, 10) << '\n';
    std::cout << "bill(10000, 5, 10)          = " << bill(10000, 5, 10) << '\n';
    std::cout << "billWithDiscount(10000, 10) = "
              << cafe::billWithDiscount(10000, 10) << '\n';
}
