#include "billing.hpp"

#include <iostream>

#define GST(p) ((p) * 5 / 100)

int main()
{
    int failures{0};
    auto check = [&failures](bool ok, const char* name) {
        std::cout << (ok ? "PASS " : "FAIL ") << name << '\n';
        if (!ok) ++failures;
    };
    check(cafe::gst(16000) == 800, "GST on Rs 160");
    check(cafe::gst(19) == 0 && cafe::gst(20) == 1, "fraction of a paisa dropped");
    check(cafe::discountOf(16800, 10) == 1680, "10% discount");
    bool same{true};
    for (long long p{0}; p <= 1'000'000; ++p) same = same && cafe::gst(p) == GST(p);
    check(same, "macro and function agree for 0..1,000,000 paise");
    return failures == 0 ? 0 : 1;
}
