// 10,000,000 calls of one gst() variant. Choose it with -DVARIANT=1..4.
#include <chrono>
#include <iostream>

#if VARIANT == 1
long long gst(long long p) { return p * 5 / 100; }
#define NAME "plain function"
#elif VARIANT == 2
inline long long gst(long long p) { return p * 5 / 100; }
#define NAME "inline function"
#elif VARIANT == 3
#define gst(p) ((p) * 5 / 100)
#define NAME "macro"
#else
__attribute__((noinline)) long long gst(long long p) { return p * 5 / 100; }
#define NAME "noinline (forced call)"
#endif

int main()
{
    constexpr long long calls{10'000'000};
    double best{1e18};
    long long sum{0};
    for (int run{0}; run < 15; ++run) {
        sum = 0;
        const auto start = std::chrono::steady_clock::now();
        for (long long i{0}; i < calls; ++i) {
            long long p{i};
            asm volatile("" : "+r"(p));   // value unknown to the optimiser
            sum += gst(p);
        }
        const std::chrono::duration<double, std::milli> d{
            std::chrono::steady_clock::now() - start};
        if (d.count() < best) best = d.count();
    }
    std::cout << NAME << ": " << best << " ms  (sum " << sum << ")\n";
}
