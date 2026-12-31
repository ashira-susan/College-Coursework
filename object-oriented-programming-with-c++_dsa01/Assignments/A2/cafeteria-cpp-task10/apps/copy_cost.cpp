#include <array>
#include <iostream>
#include <string>
#include <vector>

static int copies = 0;
struct Item {
    std::string name = "none";
    int paise = 0;
    Item() = default;
    Item(const Item& o) : name(o.name), paise(o.paise) { ++copies; }
};

void byArray(const Item items[]) { (void)items; }
void byStdArray(std::array<Item, 3> items) { (void)items; }
void byRef(const std::array<Item, 3>& items) { (void)items; }
void byVector(std::vector<Item> items) { (void)items; }

int main() {
    Item raw[3];
    std::array<Item, 3> fixed;
    std::vector<Item> grown(3);
    copies = 0; byArray(raw);       std::cout << "built-in array      " << copies << " copies\n";
    copies = 0; byStdArray(fixed);  std::cout << "std::array by value " << copies << " copies\n";
    copies = 0; byRef(fixed);       std::cout << "std::array by ref   " << copies << " copies\n";
    copies = 0; byVector(grown);    std::cout << "vector by value     " << copies << " copies\n";
    copies = 0; for (Item i : raw) (void)i;
    std::cout << "range-for by value  " << copies << " copies\n";
    copies = 0; for (const Item& i : raw) (void)i;
    std::cout << "range-for by ref    " << copies << " copies\n";
    std::cout << "sizeof(Item) " << sizeof(Item) << ", sizeof(raw) " << sizeof(raw) << '\n';
}
