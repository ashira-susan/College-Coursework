// Reference, pointer and index side by side, on an array and a growing vector.
#include <cassert>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <vector>

// noinline: all three styles time the very same compiled search loop.
__attribute__((noinline))
static std::size_t bestIndex(const int* p, std::size_t n) {
    std::size_t best = 0;
    for (std::size_t i = 1; i < n; ++i)
        if (p[i] > p[best]) best = i;
    return best;
}
static int& byReference(int* p, std::size_t n) { return p[bestIndex(p, n)]; }
static int* byPointer(int* p, std::size_t n) { return n ? p + bestIndex(p, n) : nullptr; }
static int byIndex(const int* p, std::size_t n) {
    return n ? static_cast<int>(bestIndex(p, n)) : -1;
}

int main() {
    int a[] = {4500, 12000, 8000, 6000};
    byReference(a, 4) -= 1000;
    if (int* p = byPointer(a, 4)) *p -= 1000;
    if (const int i = byIndex(a, 4); i >= 0) a[i] -= 1000;
    std::cout << "after three discounts:";
    for (int v : a) std::cout << ' ' << v;

    const int copy = byReference(a, 4);   // no & : this is a copy
    int& alias = byReference(a, 4);       // this is the element itself
    alias += 5;
    std::cout << "\ncopy " << copy << ", element " << a[1] << '\n';

    // Growing vector: the index survives reallocation.
    std::vector<int> v = {4500, 12000, 8000, 6000};
    v.shrink_to_fit();
    const int i = byIndex(v.data(), v.size());
    const std::size_t before = v.capacity();
    const int* oldData = v.data();
    const bool full = v.size() == v.capacity();
    v.push_back(1500);
    std::cout << "capacity " << before << " -> " << v.capacity()
              << (full && v.data() != oldData ? ", storage moved" : ", not moved")
              << "; v[index] = " << v[i] << '\n';

    // Reserved capacity: a reference stays valid until the reserve is exceeded.
    std::vector<int> r;
    r.reserve(20);
    r.push_back(12000);
    int& first = r.front();
    for (int k = 1; k < 20; ++k) r.push_back(k);
    assert(&first == &r.front());
    std::cout << "reserved: reference still " << first << '\n';

    // Same O(n) search; time per element for each return style.
    std::vector<int> big(1000000);
    for (std::size_t k = 0; k < big.size(); ++k)
        big[k] = static_cast<int>((k * 7919) % 100003);
    auto time = [&](const char* name, auto search) {
        volatile long long sink = 0;
        const auto t0 = std::chrono::steady_clock::now();
        for (int rep = 0; rep < 200; ++rep) {
            big[rep] += 1;
            sink = sink + search();
        }
        const auto t1 = std::chrono::steady_clock::now();
        std::cout << name << ' '
                  << std::chrono::duration<double, std::nano>(t1 - t0).count() /
                         (200.0 * big.size())
                  << " ns/element\n";
    };
    for (int run = 0; run < 3; ++run) {
        time("reference", [&] { return byReference(big.data(), big.size()); });
        time("pointer  ", [&] { return *byPointer(big.data(), big.size()); });
        time("index    ", [&] { return big[byIndex(big.data(), big.size())]; });
    }
}
