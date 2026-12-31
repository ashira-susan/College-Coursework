#include "billing.hpp"

#include <iostream>

namespace {
// Same as discountByValue, but prints from inside to reproduce the bug report.
void noisyByValue(cafe::Order order, int percent, const cafe::Order* original)
{
    order.billPaise = cafe::discounted(order.billPaise, percent);
    std::cout << "  inside  : " << order.billPaise
              << "  same object? " << std::boolalpha << (&order == original) << '\n';
}

void probe(int byValue, int& byRef, int* byPtr, const int* a, const int* b, const int* c)
{
    std::cout << "  value copy is caller's x?   " << (&byValue == a) << '\n'
              << "  reference is caller's y?    " << (&byRef == b) << '\n'
              << "  pointer holds address of z? " << (byPtr == c) << '\n';
}

void reseat(int* p) { static int other{99}; p = &other; *p += 1; }
}  // namespace

int main()
{
    using namespace cafe;
    const Order start{101, 3,
        {{"Masala dosa", 6000, 2}, {"Filter coffee", 1500, 1}, {"Vada", 2500, 1}},
        withGst(16000)};

    Order a{start};
    std::cout << "by value\n";
    noisyByValue(a, 10, &a);
    std::cout << "  stored  : " << a.billPaise << '\n';

    Order b{start};
    discountByReference(b, 10);
    std::cout << "by reference : " << b.billPaise << '\n';

    Order c{start};
    discountByPointer(&c, 10);
    std::cout << "by pointer   : " << c.billPaise << '\n';

    discountByReference(b, 10);
    std::cout << "applied twice in place : " << b.billPaise << '\n';

    const long long once{discounted(start.billPaise, 10)};
    const long long again{discounted(start.billPaise, 10)};
    std::cout << "returned value, twice  : " << once << ' ' << again << '\n';

    const Coupon student{10};
    std::cout << "payable, no coupon     : " << payable(start) << '\n'
              << "payable, with coupon   : " << payable(start, &student) << '\n';

    int x{10}, y{20}, z{30};
    std::cout << "identity\n";
    probe(x, y, &z, &x, &y, &z);
    reseat(&z);
    std::cout << "z after reseating the pointer inside a function: " << z << '\n';
}
