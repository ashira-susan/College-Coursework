// Prints the data used in the report: sizes, ranges, conversions and drift.
#include <chrono>
#include <climits>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <type_traits>
#include "parking/Money.hpp"
#include "parking/Tariff.hpp"

using namespace parking;

static void sizes() {
    std::cout << "== sizeof (bytes) ==\n"
              << "bool " << sizeof(bool) << ", int " << sizeof(int) << ", long "
              << sizeof(long) << ", long long " << sizeof(long long)
              << ", float " << sizeof(float) << ", double " << sizeof(double)
              << ", Money " << sizeof(Money) << ", VehicleType "
              << sizeof(VehicleType) << "\n== <climits> ==\n"
              << "SHRT_MAX " << SHRT_MAX << "\nINT_MIN " << INT_MIN
              << "\nINT_MAX " << INT_MAX << "\nUINT_MAX " << UINT_MAX
              << "\nLONG_MAX " << LONG_MAX << "\nLLONG_MAX " << LLONG_MAX << '\n';
}

static void conversions() {
    const bool isPeak = true;
    const int rate = 30;
    static_assert(std::is_same_v<decltype(isPeak + isPeak), int>);
    static_assert(std::is_same_v<decltype(rate * 1.25), double>);
    std::cout << "== conversions ==\n"
              << "rate * 5 / 4        = " << rate * 5 / 4 << '\n'
              << "rate * (5 / 4)      = " << rate * (5 / 4) << '\n'
              << "rate * 1.25         = " << rate * 1.25 << '\n'
              << "rate + isPeak * 7.5 = " << rate + isPeak * 7.5 << '\n'
              << "int(0.29 * 100)     = " << static_cast<int>(0.29 * 100) << '\n'
              << "llround(0.29 * 100) = " << std::llround(0.29 * 100) << '\n';
}

static void paisaBug() {
    double wallet = 99.0;
    for (int i = 0; i < 10; ++i) wallet += 0.10;   // ten 10-paise refunds
    long long paise = 9900;
    for (int i = 0; i < 10; ++i) paise += 10;
    std::cout << "== wallet check ==\n" << std::setprecision(17)
              << "double balance " << wallet << ", >= 100 ? "
              << (wallet >= 100.0 ? "yes" : "NO") << '\n'
              << "paise balance  " << paise << ", >= 10000 ? "
              << (paise >= 10000 ? "yes" : "NO") << '\n' << std::setprecision(6);
}

// n fees of 16.87 (discounted peak two-wheeler) and of 18.75 (current tariff)
static void drift() {
    std::cout << "== drift: absolute error in rupees ==\n"
              << "n,double_1687,float_1687,double_1875\n";
    for (long long n : {2000LL, 100000LL, 1500000LL, 10000000LL}) {
        double d = 0.0, t = 0.0;
        float f = 0.0f;
        for (long long i = 0; i < n; ++i) { d += 16.87; f += 16.87f; t += 18.75; }
        const double exact = static_cast<double>(n * 1687) / 100.0;
        const double exactT = static_cast<double>(n * 1875) / 100.0;
        std::cout << n << ',' << std::scientific << std::setprecision(3)
                  << std::fabs(d - exact) << ','
                  << std::fabs(static_cast<double>(f) - exact) << ','
                  << std::fabs(t - exactT) << std::defaultfloat << '\n';
    }
}

template <typename T>
static double nsPerAdd(T step) {
    constexpr int n = 50000000;
    volatile T sum = 0;             // volatile stops the loop being removed
    const auto a = std::chrono::steady_clock::now();
    for (int i = 0; i < n; ++i) sum = sum + step;
    const auto b = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::nano>(b - a).count() / n;
}

static void overflow() {
    const long long city = 1500000LL * 1500;   // every session at the lowest fee
    std::cout << "== overflow ==\n"
              << "lowest city day (paise) " << city << "\nas 32-bit int           "
              << static_cast<int>(city) << '\n';
}

int main() {
    sizes();
    conversions();
    paisaBug();
    overflow();
    drift();
    std::cout << "== ns per addition ==\nlong long " << nsPerAdd<long long>(1687)
              << "\ndouble " << nsPerAdd<double>(16.87) << '\n';
}
