#include <climits>
#include <iostream>
#include "parking/Expressions.hpp"
#include "parking/Money.hpp"

using namespace parking;

int main() {
    int failed = 0, checks = 0;
    auto check = [&](bool ok) { ++checks; if (!ok) ++failed; };

    for (int h = 0; h < 24; ++h) {
        const bool want = h == 9 || h == 10 || h == 18 || h == 19 || h == 20;
        check(expr::isPeakHour(h) == want);
        check(expr::kPeakTable[h] == want);
    }
    // Count hours independently while walking through every minute of 10 days.
    int hours = 0;
    for (int d = 1; d <= 14400; ++d) {
        if (d % 60 == 1) ++hours;
        check(expr::billableHours(d) == hours);
    }
    for (long long p = 0; p <= 200000; p += 100) {
        const Money base = Money::fromPaise(p);
        check(expr::surchargedPaise(p, true) ==
              (base + base.percent(tariff::kPeakSurchargePercent)).paise());
    }
    check(expr::billableHours(INT_MAX) == INT_MAX / 60 + 1);
    for (int a = -100; a <= 100; ++a)
        for (int b = -9; b <= 9; ++b)
            if (b != 0) check((a / b) * b + a % b == a);

    std::cout << checks - failed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
