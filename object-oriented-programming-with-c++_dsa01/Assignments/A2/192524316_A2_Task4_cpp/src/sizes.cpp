// Code size: one larger function used at 16 call sites. Toggle with -DFORCE.
#include <cstdio>
#ifdef FORCE
#define HOW inline __attribute__((always_inline))
#else
#define HOW __attribute__((noinline))
#endif

HOW void printBill(long long p)
{
    const long long tax{p * 5 / 100};
    std::printf("Subtotal %lld.%02lld  GST %lld.%02lld  Total %lld.%02lld\n",
                p / 100, p % 100, tax / 100, tax % 100,
                (p + tax) / 100, (p + tax) % 100);
}

#define FOUR(a) printBill(v[a]); printBill(v[a + 1]); printBill(v[a + 2]); printBill(v[a + 3]);

void printAll(const long long* v) { FOUR(0) FOUR(4) FOUR(8) FOUR(12) }
