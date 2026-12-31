#include "billing.hpp"

#include <chrono>
#include <iostream>

using cafe::Order;

__attribute__((noinline)) long long byValue(Order o) { return o.billPaise; }
__attribute__((noinline)) long long byRef(Order& o) { return o.billPaise; }
__attribute__((noinline)) long long byConstRef(const Order& o) { return o.billPaise; }

template <class F>
double nsPerCall(F f)
{
    double best{1e9};
    for (int run{0}; run < 7; ++run) {
        const auto start = std::chrono::steady_clock::now();
        for (int i{0}; i < 2'000'000; ++i) {
            const long long v{f()};
            asm volatile("" : : "r"(v) : "memory");
        }
        const std::chrono::duration<double, std::nano> d{
            std::chrono::steady_clock::now() - start};
        if (d.count() / 2e6 < best) best = d.count() / 2e6;
    }
    return best;
}

int main()
{
    Order o{};
    std::cout << "long long " << sizeof(long long) << "\nreference/pointer " << sizeof(Order*)
              << "\nItem " << sizeof(cafe::Item) << "\nOrder (5 items) " << sizeof(Order)
              << "\nby value     " << nsPerCall([&] { return byValue(o); }) << " ns"
              << "\nby reference " << nsPerCall([&] { return byRef(o); }) << " ns"
              << "\nby const ref " << nsPerCall([&] { return byConstRef(o); }) << " ns\n";
    struct Big { int token; int count; cafe::Item items[20]; long long bill; };
    std::cout << "Order (20 items) " << sizeof(Big) << '\n';
}
