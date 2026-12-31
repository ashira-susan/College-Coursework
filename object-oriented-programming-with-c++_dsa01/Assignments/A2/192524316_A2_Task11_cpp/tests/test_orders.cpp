#include <iostream>
#include <stdexcept>
#include "order.hpp"

static int passed = 0, total = 0;
static void check(bool ok, const char* name)
{
    ++total;
    passed += ok;
    std::cout << (ok ? "PASS " : "FAIL ") << name << '\n';
}

int main()
{
    using namespace cafe;

    Order a, b, empty;
    a.add(25000);
    b.add(31000);
    check(!costlier(a, b) && costlier(b, a), "costlier follows payable amount");
    check(combined(a, b) == 26250 + 32550, "combined adds GST-inclusive totals");
    check(!costlier(a, a), "equal orders: neither is costlier");
    check(empty.payable() == 0 && combined(a, empty) == a.payable(), "empty order adds nothing");

    Order counter;
    for (int i = 0; i < 5; ++i) counter.add(1000);
    check(!counter.add(1000) && counter.items() == 5, "sixth item rejected");

    Order pre{Order::kPreorderLimit};
    for (int i = 0; i < 20; ++i) pre.add(1000);
    check(!pre.add(1000) && pre.items() == 20, "pre-order stops at 20");

    check(!empty.add(-1) && empty.items() == 0, "negative price rejected");

    Order d;
    d.add(10000);
    d.apply(Discount::Student, 10);
    d.apply(Discount::Combo, 15);
    check(d.discount() == Discount::Combo && d.payable() == 8925, "discounts not combined");

    bool threw = false;
    try { d.apply(Discount::Combo, 101); } catch (const std::invalid_argument&) { threw = true; }
    check(threw, "invalid percent throws");

    std::cout << passed << '/' << total << " passed\n";
    return passed == total ? 0 : 1;
}
