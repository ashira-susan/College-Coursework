#include <iostream>

void bump(int a, int& b, int* c) { a += 5; b += 5; *c += 5; }

int main()
{
    int x = 10, y = 20, z = 30;
    bump(x, y, &z);
    std::cout << x << ' ' << y << ' ' << z << '\n';
    int& r = y;
    r *= 2;
    std::cout << y << ' ' << r << '\n';
}
