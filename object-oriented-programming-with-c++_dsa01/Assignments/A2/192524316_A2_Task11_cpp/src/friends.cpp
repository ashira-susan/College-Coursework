#include <iostream>

class Order {
    int items;
    long long paise;
public:
    Order(int i, long long p) : items(i), paise(p) {}
    friend bool costlier(const Order& a, const Order& b);
    friend long long combined(const Order& a, const Order& b);
};

bool costlier(const Order& a, const Order& b)
{
    return a.paise > b.paise;          // TODO 1
}

long long combined(const Order& a, const Order& b)
{
    return a.paise + b.paise;          // TODO 2
}

int main()
{
    Order a(3, 25000), b(2, 31000);
    std::cout << std::boolalpha << costlier(a, b) << ' ' << combined(a, b) << '\n';

    Order p(2, 18000), q(4, 18000);    // equal cost, different item count
    std::cout << costlier(p, q) << ' ' << costlier(q, p) << ' ' << combined(p, q) << '\n';

    Order empty(0, 0);
    std::cout << costlier(empty, a) << ' ' << costlier(a, empty) << ' '
              << combined(a, empty) << ' ' << combined(empty, empty) << '\n';
}
