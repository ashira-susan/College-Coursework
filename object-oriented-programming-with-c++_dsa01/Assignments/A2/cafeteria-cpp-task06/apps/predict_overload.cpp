#include <iostream>

void price(int paise) { std::cout << "int "; }
void price(double rupees) { std::cout << "double "; }
void price(const char* nm) { std::cout << "name "; }

int main()
{
    price(250);
    price(2.5);
    price('A');
    price("tea");
    price(2.5f);
    price(true);
    std::cout << '\n';
}
