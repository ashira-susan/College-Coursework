#include <iostream>
#include <stdexcept>
#include "cafeteria/cafeteria.hpp"

using namespace cafeteria;

int main() {
    int passed = 0, failed = 0;
    auto check = [&](bool ok) { ok ? ++passed : ++failed; };

    Order o;
    check(priciest(o) == nullptr);
    check(bill(o) == 0);
    check(addItem(o, "Meals", 6000));
    const Item* first = &o.item(0);
    check(addItem(o, "Masala dosa", 4000));
    check(addItem(o, "Coffee", 1500));
    check(bill(o) == 12075);                          // 11500 + 5%
    check(bill(o, Discount::Student) == 10868);       // 10350 + 517.5 up
    check(bill(o, Discount::Combo) == 10264);         // 9775 + 488.75 up
    check(bill(o, Discount::None, 0) == 11500);
    check(o.subtotalPaise() == 11500);                // bill() changed nothing
    check(priciest(o)->name == "Meals");
    check(!addItem(o, "Free", 0));
    check(!addItem(o, "Bad", -100));
    check(!addItem(o, "", 100));
    check(addItem(o, "Tea", 1000));
    check(addItem(o, "Vada", 1000));
    check(!addItem(o, "Sixth", 1000) && o.size() == 5);
    check(first == &o.item(0));                       // pointers stayed valid

    Order pre(Channel::Preorder);
    for (int i = 0; i < 20; ++i) check(addItem(pre, "Idli", 500));
    check(!addItem(pre, "21st", 500));
    check(costlier(o, pre) && !costlier(pre, o) && !costlier(o, o));

    bool threw = false;
    try { o.item(7); } catch (const std::out_of_range&) { threw = true; }
    check(threw);                                     // the items[7] fault
    threw = false;
    try { bill(o, Discount::None, -1); } catch (const std::invalid_argument&) { threw = true; }
    check(threw);

    TokenRegister t;
    check(nextToken(t, Block::A, 20261230) == 1);
    check(nextToken(t, Block::A, 20261230) == 2);
    check(nextToken(t, Block::B, 20261230) == 1);     // separate series
    check(nextToken(t, Block::A, 20261231) == 1);     // restarts next morning
    threw = false;
    try { nextToken(t, Block::A, 20261230); } catch (const std::invalid_argument&) { threw = true; }
    check(threw);

    std::cout << passed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
