// Checks the redesigned billing functions.
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include "cafeteria/cafeteria.hpp"

using namespace cafeteria;

// True if billPaise(T) compiles.
template <typename T, typename = void>
struct Billable : std::false_type {};
template <typename T>
struct Billable<T, std::void_t<decltype(billPaise(std::declval<T>()))>>
    : std::true_type {};

static_assert(Billable<int>::value && Billable<long>::value &&
              Billable<long long>::value);
static_assert(!Billable<double>::value && !Billable<float>::value);
static_assert(!Billable<const char*>::value);

int main() {
    int passed = 0, failed = 0;
    auto check = [&](bool ok) { ok ? ++passed : ++failed; };
    auto throwsFor = [](long long paise) {
        try { billPaise(paise); } catch (const std::invalid_argument&) { return true; }
        return false;
    };

    check(billPaise(250) == 263);            // 250 + 12.5, half up
    check(billPaise(250L) == 263);
    check(billPaise(250LL) == 263);
    check(billPaise(0) == 0);
    check(billPaise(11500, Discount::Student) == 10868);
    check(billPaise(11500, Discount::Combo) == 10264);
    check(throwsFor(-1));
    check(throwsFor(kMaxSubtotalPaise + 1));

    Order o;
    addItem(o, "Meals", 6000);
    addItem(o, "Masala dosa", 4000);
    addItem(o, "Coffee", 1500);
    for (Discount d : {Discount::None, Discount::Student, Discount::Combo})
        for (int gst : {0, 5, 12, 18})
            check(bill(o, d, gst) == billPaise(o.subtotalPaise(), d, gst));

    std::cout << passed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
