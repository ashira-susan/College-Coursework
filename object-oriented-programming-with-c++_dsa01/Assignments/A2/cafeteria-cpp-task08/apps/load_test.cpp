// The same work through the header and separately compiled modules.
#include <chrono>
#include <iostream>
#include "cafeteria/cafeteria.hpp"

using namespace cafeteria;

int main() {
    Order o;
    for (long long p : {6000, 4000, 1500, 1000, 1000}) addItem(o, "item", p);
    long long sum = 0;
    const auto a = std::chrono::steady_clock::now();
    for (int i = 0; i < 250000; ++i) sum += bill(o);
    const auto b = std::chrono::steady_clock::now();
    std::cout << "modules:     250000 bills, sum " << sum << ", "
              << std::chrono::duration<double, std::milli>(b - a).count() << " ms\n";
}
