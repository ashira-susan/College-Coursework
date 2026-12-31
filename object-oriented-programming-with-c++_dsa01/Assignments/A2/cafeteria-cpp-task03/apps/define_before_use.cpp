// Alternative: one file, no header, no prototypes; callees come first.
#include <chrono>
#include <iostream>
#include <vector>

struct Order {
    std::vector<long long> prices;
};

static long long percentOf(long long paise, int percent) {
    return (paise * percent + 50) / 100;
}
static long long subtotal(const Order& o) {
    long long total = 0;
    for (long long p : o.prices) total += p;
    return total;
}
static long long bill(const Order& o) {
    const long long s = subtotal(o);
    return s + percentOf(s, 5);
}

int main() {
    const Order o{{6000, 4000, 1500, 1000, 1000}};
    long long sum = 0;
    const auto a = std::chrono::steady_clock::now();
    for (int i = 0; i < 250000; ++i) sum += bill(o);
    const auto b = std::chrono::steady_clock::now();
    std::cout << "single file: 250000 bills, sum " << sum << ", "
              << std::chrono::duration<double, std::milli>(b - a).count() << " ms\n";
}
