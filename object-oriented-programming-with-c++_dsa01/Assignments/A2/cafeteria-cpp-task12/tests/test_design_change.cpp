#include <iostream>
#include <stdexcept>

#include "cafeteria/cafeteria.hpp"
#include "cafeteria/discount_rule.hpp"

using namespace cafeteria;

static int passed = 0, failed = 0;
static void check(bool ok, const char* name) {
    if (ok) ++passed;
    else { ++failed; std::cout << "FAIL " << name << '\n'; }
}

static_assert(chooseDiscount(true, true) == Discount::Combo, "no stacking");
static_assert(chooseDiscount(true, false) == Discount::Student, "student");
static_assert(chooseDiscount(false, false) == Discount::None, "none");

int main() {
    Order counter, pre(Channel::Preorder);
    for (int i = 0; i < 5; ++i) check(addItem(counter, "x", 1000), "counter add");
    check(!addItem(counter, "x", 1000), "counter 6th rejected");
    for (int i = 0; i < 20; ++i) check(addItem(pre, "x", 1000), "preorder add");
    check(!addItem(pre, "x", 1000), "preorder 21st rejected");
    check(pre.subtotalPaise() == 20000, "preorder subtotal");
    check(costlier(pre, counter) && !costlier(counter, pre), "costlier");

    check(bill(counter) == 5250, "plain bill unchanged");
    check(billPaise(11500, Discount::Student) == 10868, "student unchanged");
    check(billPaise(11500, chooseDiscount(true, true)) == 10264, "combo only");
    check(billPaise(11500, Discount::Student, 12) == 11592, "student, GST 12");

    TokenRegister t;
    for (int i = 1; i <= 3; ++i) check(nextToken(t, Block::A, 20261231) == i, "A series");
    check(nextToken(t, Block::B, 20261231) == 1, "B starts at 1");
    check(nextToken(t, Block::C, 20261231) == 1, "C starts at 1");
    check(nextToken(t, Block::A, 20261231) == 4, "A unaffected");
    check(nextToken(t, Block::A, 20270101) == 1, "new day");
    bool threw = false;
    try { nextToken(t, Block::A, 20261231); }
    catch (const std::invalid_argument&) { threw = true; }
    check(threw, "clock set back");

    std::cout << "design_tests: " << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
