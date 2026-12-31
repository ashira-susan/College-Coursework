#include <chrono>
#include <iostream>
#include <vector>
#include "../src/designs.cpp"

template <class T, class F>
double nsPerCall(const std::vector<T>& v, F compare)
{
    constexpr int kRounds = 20000;
    long long hits = 0;
    const auto start = std::chrono::steady_clock::now();
    for (int r = 0; r < kRounds; ++r) {
        for (std::size_t i = 1; i < v.size(); ++i) hits += compare(v[i - 1], v[i]);
        asm volatile("" : "+r"(hits) : : "memory");   // keep the loop alive
    }
    const std::chrono::duration<double, std::nano> d = std::chrono::steady_clock::now() - start;
    return d.count() / (double(kRounds) * (v.size() - 1));
}

int main()
{
    std::vector<FriendOrder> f;
    std::vector<MemberOrder> m;
    std::vector<GetterOrder> g;
    for (long long i = 0; i < 1001; ++i) {
        const long long paise = (i * 7919) % 50000;
        f.emplace_back(paise);
        m.emplace_back(paise);
        g.emplace_back(paise);
    }
    for (int run = 0; run < 5; ++run)
        std::cout << nsPerCall(f, useFriend) << ' ' << nsPerCall(m, useMember) << ' '
                  << nsPerCall(g, useGetter) << '\n';
}
