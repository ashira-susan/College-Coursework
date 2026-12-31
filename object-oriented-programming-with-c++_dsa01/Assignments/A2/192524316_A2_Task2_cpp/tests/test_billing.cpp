#include "billing.hpp"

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
    using namespace cafe;
    Order o{1, 0, {}, 16800};
    discountByValue(o, 10);
    check(o.billPaise == 16800, "value leaves bill unchanged");
    discountByReference(o, 10);
    check(o.billPaise == 15120, "reference changes bill");
    o.billPaise = 16800;
    discountByPointer(&o, 10);
    check(o.billPaise == 15120, "pointer changes bill");
    discountByPointer(nullptr, 10);
    check(true, "null pointer is ignored");
    check(withGst(16000) == 16800, "default GST 5%");
    check(withGst(16000, 18) == 18880, "stated GST 18%");
    check(discounted(12345, 10) == 11110, "half paisa rounds discount up");
    check(discounted(16800, 0) == 16800 && discounted(16800, 100) == 0, "0 and 100 percent");
    bool threw{false};
    try { (void)discounted(16800, 101); } catch (const std::invalid_argument&) { threw = true; }
    check(threw, "101 percent rejected");
    const Coupon c{10};
    check(payable(o) == 15120 && payable(o, &c) == 13608 && o.billPaise == 15120,
          "optional coupon, order unchanged");
    std::cout << total - failures << '/' << total << " passed\n";
    return failures == 0 ? 0 : 1;
}
