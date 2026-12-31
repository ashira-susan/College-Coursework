#include <iostream>

// The first version: every field was made public so that orders could be compared.
struct Order {
    int items;
    long long paise;
};

int main()
{
    Order a{3, 25000};
    a.items = -2;          // compiles: no rule can stop it
    a.paise = -500;
    std::cout << a.items << ' ' << a.paise << '\n';
}
