#include "billing.hpp"
#include "../src/overloads.hpp"

#include <iostream>
#include <stdexcept>

namespace {
int total{0}, failures{0};
void check(bool ok, const char* name)
{
    ++total;
    std::cout << (ok ? "PASS " : "FAIL ") << name << '\n';
    if (!ok) ++failures;
}
}  // namespace

int main()
{
    using cafe::bill;
    check(bill(10000) == 10500, "both defaults");
    check(bill(10000, 12) == 11200, "GST given");
    check(bill(10000, 5, 10) == 9450, "both given");
    check(bill(0) == 0, "zero amount");
    check(bill(10) == 11, "half paisa rounds up");
    check(bill(10000, 5, 100) == 0, "full discount");
    bool threw{false};
    try { bill(10000, 5, 101); } catch (const std::invalid_argument&) { threw = true; }
    check(threw, "101% discount rejected");

    bool same{true};
    for (long long p{0}; p <= 200000; p += 7)
        for (int g : {0, 5, 12, 18})
            for (int d : {0, 10, 25}) {
                same = same && bill(p, g, d) == alt::bill(p, g, d);
                if (d == 0) same = same && bill(p, g) == alt::bill(p, g);
            }
    check(same, "defaults and overloads agree");

    std::cout << total - failures << '/' << total << " passed\n";
    return failures == 0 ? 0 : 1;
}
