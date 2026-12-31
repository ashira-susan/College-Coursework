#include <iostream>

class Money {
    long long paise;
public:
    Money(long long p) : paise(p) {}     // deliberately not explicit
    bool moreThan(const Money& o) const { return paise > o.paise; }
    friend bool greater(const Money& a, const Money& b) { return a.paise > b.paise; }
};

int main()
{
    Money a{25000};
    std::cout << std::boolalpha << greater(a, 100) << ' ' << greater(30000, a) << ' '
              << a.moreThan(100) << '\n';
    // 30000 .moreThan(a);   the left side of a member call is never converted
}
