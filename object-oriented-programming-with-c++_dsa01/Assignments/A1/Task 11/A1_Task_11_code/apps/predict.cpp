#include <iostream>

int main()
{
    int m = 4, n = 6;
    std::cout << m + n * 3 << ' ' << (m + n) * 3 << '\n';
    int p = ++m + n--;
    std::cout << p << ' ' << m << ' ' << n << '\n';
    std::cout << (m < n ? m : n) << ' ' << n * 3 % 4 << '\n';
    std::cout << 17 / 4 << ' ' << 17 % 4 << ' ' << -17 / 4 << ' '
              << -17 % 4 << '\n';
    int total = 0;
    for (int i = 1; i < 20; i *= 3) total += i;
    std::cout << total << '\n';
}
