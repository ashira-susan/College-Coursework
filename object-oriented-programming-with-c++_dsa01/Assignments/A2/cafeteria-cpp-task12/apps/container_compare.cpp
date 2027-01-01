#include <array>
#include <cstdlib>
#include <iostream>
#include <new>
#include <vector>

#include "cafeteria/array_order.hpp"

using namespace cafeteria;

static std::size_t allocations = 0;
void* operator new(std::size_t n) {
    ++allocations;
    if (void* p = std::malloc(n)) return p;
    throw std::bad_alloc();
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }

struct WithArray  { long long prices[5]{}; std::size_t count = 0; };
struct WithStd    { std::array<long long, 5> prices{}; std::size_t count = 0; };
struct WithVector { std::vector<long long> prices; };

int main() {
    std::cout << "sizeof long long        " << sizeof(long long) << '\n'
              << "sizeof built-in version " << sizeof(WithArray) << '\n'
              << "sizeof std::array       " << sizeof(WithStd) << '\n'
              << "sizeof std::vector      " << sizeof(WithVector) << '\n'
              << "sizeof CounterOrder     " << sizeof(arrays::CounterOrder) << '\n'
              << "sizeof PreorderOrder    " << sizeof(arrays::PreorderOrder) << '\n';

    for (int n : {5, 20}) {
        allocations = 0;
        WithVector v;
        for (int i = 0; i < n; ++i) v.prices.push_back(100);
        const std::size_t grow = allocations;

        allocations = 0;
        WithVector r;
        r.prices.reserve(n);
        for (int i = 0; i < n; ++i) r.prices.push_back(100);
        const std::size_t reserved = allocations;

        allocations = 0;
        WithVector c = v;
        const std::size_t copied = allocations;
        std::cout << n << " items: vector allocations " << grow
                  << ", with reserve " << reserved
                  << ", per copy " << copied << '\n';
    }
    allocations = 0;
    arrays::PreorderOrder a;
    for (int i = 0; i < 20; ++i) (void)a.addItem(100);
    arrays::PreorderOrder b = a;
    std::cout << "array order, 20 adds and a copy: " << allocations
              << " allocations (copy size " << b.size() << ")\n";
}
