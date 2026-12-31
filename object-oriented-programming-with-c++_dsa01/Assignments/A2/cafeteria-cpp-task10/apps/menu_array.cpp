#include <iostream>
#include <string>

class Item {
    std::string name;
    int paise;
public:
    Item() : name("none"), paise(0) {}                               // TODO 1
    Item(const std::string& n, int p) : name(n), paise(p) {}
    int price() const { return paise; }
    void print() const { std::cout << name << ' ' << paise << '\n'; }
};

int total(const Item items[], int n)
{
    int sum = 0;                                                     // TODO 2
    for (int i = 0; i < n; ++i) sum += items[i].price();
    return sum;
}

int main()
{
    Item menu[3] = { Item("Tea", 1000), Item("Vada", 1500) };
    for (const Item& i : menu) i.print();
    std::cout << "Total " << total(menu, 3) << '\n';
    return 0;
}
