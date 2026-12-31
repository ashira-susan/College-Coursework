#include <iostream>

#define GST(p) ((p) * 5 / 100)
#define SQUARE(x) x * x
#define SQUARE_SAFE(x) ((x) * (x))

inline int square(int x) { return x * x; }

int next()
{
    static int calls{0};
    ++calls;
    std::cout << "  next() run " << calls << '\n';
    return 5;
}

int main()
{
    std::cout << "SQUARE(2+3)      = " << SQUARE(2 + 3) << '\n';
    std::cout << "SQUARE_SAFE(2+3) = " << SQUARE_SAFE(2 + 3) << '\n';
    std::cout << "square(2+3)      = " << square(2 + 3) << '\n';
    std::cout << "100 / SQUARE(5)  = " << 100 / SQUARE(5) << '\n';

    long long i{1000};
    const long long g{GST(i++)};
    std::cout << "GST(i++) = " << g << ", i = " << i << '\n';

    std::cout << "SQUARE_SAFE(next())\n";
    const int s{SQUARE_SAFE(next())};
    std::cout << "  result " << s << "\nsquare(next())\n";
    const int t{square(next())};
    std::cout << "  result " << t << '\n';

    std::cout << "GST(999.9) = " << GST(999.9) << '\n';
}
