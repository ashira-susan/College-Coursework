#include "order.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <type_traits>

using namespace cafe;

namespace {
int total{0}, failures{0};
void check(bool ok, const char* name)
{
    ++total;
    std::cout << (ok ? "PASS " : "FAIL ") << name << '\n';
    if (!ok) ++failures;
}
template <class F>
bool throws(F f)
{
    try { f(); } catch (const std::exception&) { return true; }
    return false;
}
}  // namespace

int main()
{
    check(throws([] { MenuItem m{"Tea", -1}; }), "negative price rejected");
    check(throws([] { MenuItem m{"", 100}; }), "empty name rejected");
    MenuItem tea{"Tea", 1000};
    check(throws([&] { tea.setPrice(-5); }) && tea.pricePaise() == 1000,
          "bad update keeps old price");
    check(throws([] { Order o{0}; }), "token 0 rejected");

    Order o{1};
    check(o.total() == 0 && o.count() == 0, "new order is empty");
    bool all{true};
    for (int i{0}; i < 5; ++i) all = all && o.addItem(tea);
    check(all, "five items accepted");
    check(!o.addItem(tea) && o.count() == 5, "sixth item refused");
    check(throws([&] { o.item(5); }) && throws([&] { o.item(-1); }), "index checked");
    check(o.total() == 5000 && o.gst() == 250, "total and GST");

    tea.setPrice(1200);
    check(o.total() == 5000, "order keeps the price it was billed at");
    static_assert(!std::is_default_constructible_v<MenuItem>);

    std::ostringstream out;
    const Order& view{o};
    view.print(out);
    check(out.str().find("52.50") != std::string::npos, "const order prints");

    std::cout << total - failures << '/' << total << " passed\n";
    return failures == 0 ? 0 : 1;
}
