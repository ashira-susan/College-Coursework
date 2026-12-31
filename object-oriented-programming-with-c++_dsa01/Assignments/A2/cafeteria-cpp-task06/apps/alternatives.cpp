// Task 6 alternative: a template, a Price struct, and what each call copies.
#include <cstdlib>
#include <iostream>
#include <new>
#include <string>
#include <type_traits>

static long long allocations = 0;
void* operator new(std::size_t n) {
    ++allocations;
    if (void* p = std::malloc(n)) return p;
    throw std::bad_alloc{};
}
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }

template <typename T>
void price(T) {
    if constexpr (std::is_same_v<T, int>) std::cout << "int ";
    else if constexpr (std::is_same_v<T, double>) std::cout << "double ";
    else if constexpr (std::is_same_v<T, char>) std::cout << "char ";
    else if constexpr (std::is_same_v<T, const char*>) std::cout << "name ";
    else if constexpr (std::is_same_v<T, float>) std::cout << "float ";
    else if constexpr (std::is_same_v<T, bool>) std::cout << "bool ";
    else std::cout << "other ";
}

namespace mixed {  // overloads plus a template fallback
void show(int)         { std::cout << "int "; }
void show(double)      { std::cout << "double "; }
void show(const char*) { std::cout << "name "; }
template <typename T> void show(T) { std::cout << "T "; }
}

struct Price {
    enum class Kind { Paise, Name };
    Kind kind;
    long long paise;
    std::string name;
};
__attribute__((noinline)) std::size_t byValue(Price p) { return p.name.size(); }
__attribute__((noinline)) std::size_t byConstRef(const Price& p) { return p.name.size(); }

int main() {
    std::cout << "template: ";
    price(250); price(2.5); price('A'); price("tea"); price(2.5f); price(true);
    std::cout << "\nmixed:    ";
    using mixed::show;
    show(250); show(2.5); show('A'); show("tea"); show(2.5f); show(true);

    std::cout << "\nsizeof: int " << sizeof(int) << ", double " << sizeof(double)
              << ", pointer " << sizeof(const char*) << ", std::string "
              << sizeof(std::string) << ", Price " << sizeof(Price) << '\n';

    const Price p{Price::Kind::Name, 0, "a menu item name that is long"};
    std::size_t total = 0;
    long long before = allocations;
    for (int i = 0; i < 1000; ++i) total += byValue(p);
    std::cout << "by value:     " << allocations - before << " allocations in 1000 calls\n";
    before = allocations;
    for (int i = 0; i < 1000; ++i) total += byConstRef(p);
    std::cout << "by const ref: " << allocations - before << " allocations in 1000 calls\n";
    return total ? 0 : 1;
}
