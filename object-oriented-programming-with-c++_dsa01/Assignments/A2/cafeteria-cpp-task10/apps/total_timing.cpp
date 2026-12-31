#include <algorithm>
#include <chrono>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>

struct Item { std::string name = "none"; int paise = 1; };

template <typename F>
double nsPerItem(std::size_t n, F sum) {
    const std::size_t reps = 20000000 / n;
    double best = 1e18;
    volatile long long sink = 0;
    for (int trial = 0; trial < 5; ++trial) {
        const auto a = std::chrono::steady_clock::now();
        for (std::size_t r = 0; r < reps; ++r) sink = sink + sum();
        const std::chrono::duration<double, std::nano> d = std::chrono::steady_clock::now() - a;
        best = std::min(best, d.count() / (reps * n));
    }
    return best;
}

int main() {
    std::cout << "n objects pointers shuffled (ns per item)\n";
    for (std::size_t n : {1000, 10000, 100000, 1000000}) {
        std::vector<Item> objects(n);
        std::vector<std::unique_ptr<Item>> pointers;
        for (std::size_t i = 0; i < n; ++i) pointers.push_back(std::make_unique<Item>());
        const auto viaPointers = [&] { long long s = 0; for (const auto& p : pointers) s += p->paise; return s; };
        const double a = nsPerItem(n, [&] { long long s = 0; for (const Item& i : objects) s += i.paise; return s; });
        const double b = nsPerItem(n, viaPointers);
        std::shuffle(pointers.begin(), pointers.end(), std::mt19937(1));
        const double c = nsPerItem(n, viaPointers);
        std::cout << n << ' ' << a << ' ' << b << ' ' << c << '\n';
    }
}
