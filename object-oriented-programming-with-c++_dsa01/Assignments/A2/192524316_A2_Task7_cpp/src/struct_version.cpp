// The alternative: public data and free functions.
#include <iostream>
#include <string>

struct MenuItem { std::string name; long long pricePaise; };
struct Order { int token; int count; MenuItem items[5]; };

bool addItem(Order& o, const MenuItem& m)
{
    if (o.count >= 5 || m.pricePaise < 0) return false;
    o.items[o.count++] = m;
    return true;
}

long long total(const Order& o)
{
    long long sum{0};
    for (int i{0}; i < o.count && i < 5; ++i) sum += o.items[i].pricePaise;
    return sum;
}

int main()
{
    Order o{1, 0, {}};
    addItem(o, {"Masala dosa", 6000});
    std::cout << "after addItem    : " << total(o) << '\n';

    o.items[0].pricePaise = -6000;          // bypasses every check
    std::cout << "negative price   : " << total(o) << '\n';

    o.count = 7;                            // compiles without complaint
    std::cout << "count now        : " << o.count << '\n';

    o.token = 0;                            // token rule broken too
    std::cout << "token now        : " << o.token << '\n';
}
