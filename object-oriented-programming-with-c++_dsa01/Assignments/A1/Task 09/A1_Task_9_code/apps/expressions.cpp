// Evidence for Task 5: correct forms beside tempting wrong ones, and timing.
#include <chrono>
#include <iostream>
#include <vector>
#include "parking/Expressions.hpp"

using namespace parking;

static void traps() {
    const int d = 120, h = 14;
    long long fee = 1500;
    std::cout << "== wrong forms (compiler warnings are expected) ==\n";
    std::cout << "d / 60 + d % 60 != 0 ? 1 : 0  -> "
              << (d / 60 + d % 60 != 0 ? 1 : 0) << "  (correct: "
              << expr::billableHours(d) << ")\n";
    std::cout << "(d + 59 / 60)                 -> " << (d + 59 / 60) << '\n';
    std::cout << "9 <= h < 11, h = 14           -> " << (9 <= h < 11) << '\n';
    fee *= 5 / 4;
    std::cout << "fee *= 5 / 4                  -> " << fee << '\n';
    std::cout << "fee * (25 / 100)              -> " << fee * (25 / 100) << '\n';
}

static void increments() {
    int x = 5;
    const int post = x++;
    std::cout << "== increments ==\npost = x++ : post " << post << ", x " << x;
    x = 5;
    const int pre = ++x;
    std::cout << "\npre  = ++x : pre  " << pre << ", x " << x << '\n';
    int i = 5;
    i = i++;   // deliberately bad: defined since C++17, but does nothing
    std::cout << "i = i++ from 5 leaves i = " << i << '\n';
}

static void negatives() {
    std::cout << "== / and % ==\n";
    const int pairs[][2] = {{17, 4}, {-17, 4}, {17, -4}, {-17, -4}};
    for (const auto& v : pairs)
        std::cout << v[0] << " / " << v[1] << " = " << v[0] / v[1] << ", "
                  << v[0] << " % " << v[1] << " = " << v[0] % v[1] << '\n';
}

template <typename F>
static double nsPerCheck(const std::vector<int>& hours, F check) {
    long long hits = 0;
    const auto a = std::chrono::steady_clock::now();
    for (int r = 0; r < 50; ++r)
        for (int h : hours) hits += check(h);
    const auto b = std::chrono::steady_clock::now();
    volatile long long sink = hits;   // keeps the loop from being removed
    (void)sink;
    return std::chrono::duration<double, std::nano>(b - a).count() /
           (50.0 * hours.size());
}

int main() {
    traps();
    increments();
    negatives();
    std::vector<int> hours(1000000);
    unsigned seed = 12345;
    for (int& h : hours) {
        seed = seed * 1103515245u + 12345u;
        h = static_cast<int>((seed >> 16) % 24);
    }
    std::cout << "== peak check ==\nsizeof table " << sizeof(expr::kPeakTable)
              << " bytes\n";
    for (int run = 0; run < 3; ++run)
        std::cout << "expression "
                  << nsPerCheck(hours, [](int h) { return expr::isPeakHour(h); })
                  << " ns, table "
                  << nsPerCheck(hours, [](int h) { return expr::kPeakTable[h]; })
                  << " ns\n";
}
