#include <iostream>
#include <stdexcept>

#include "cafeteria/array_order.hpp"

using namespace cafeteria;

using arrays::AddResult;

static int passed = 0, failed = 0;
static void check(bool ok, const char* name) {
    if (ok) ++passed;
    else { ++failed; std::cout << "FAIL " << name << '\n'; }
}

template <typename O>
static void fill(O& o, std::size_t n) {
    for (std::size_t i = 0; i < n; ++i) (void)o.addItem(100);
}

template <typename O>
static bool throwsAt(const O& o, std::size_t i) {
    try { (void)o.price(i); } catch (const std::out_of_range&) { return true; }
    return false;
}

template <typename O>
static void boundTests() {
    const std::size_t cap = O::capacity();

    O empty;                                      // 0 items
    check(empty.size() == 0, "empty size");
    check(empty.subtotalPaise() == 0, "empty subtotal");
    check(throwsAt(empty, 0), "read from empty");

    O full;                                       // exactly capacity
    fill(full, cap);
    check(full.size() == cap, "full size");
    check(full.subtotalPaise() == 100LL * cap, "full subtotal");
    check(full.price(cap - 1) == 100, "last item");
    check(throwsAt(full, cap), "read one past end");

    check(full.addItem(100) == AddResult::Full, "one too many");
    check(full.size() == cap, "size unchanged");
    check(full.subtotalPaise() == 100LL * cap, "subtotal unchanged");

    O o;                                          // bad prices
    check(o.addItem(-1) == AddResult::NegativePrice, "negative");
    check(o.addItem(kMaxPricePaise + 1) == AddResult::PriceTooHigh, "too high");
    check(o.size() == 0, "nothing stored");
    check(o.addItem(0) == AddResult::Added, "zero allowed");
    check(o.addItem(kMaxPricePaise) == AddResult::Added, "maximum allowed");

    O copy = o;                                   // independence of copies
    (void)o.addItem(100);
    check(copy.size() == 2 && o.size() == 3, "copy independent");
}

int main() {
    boundTests<arrays::CounterOrder>();
    boundTests<arrays::PreorderOrder>();
    std::cout << "array_tests: " << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
