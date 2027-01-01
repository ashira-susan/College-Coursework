#include <iostream>
#include <malloc.h>
#include <memory>
#include <string>

struct Item {
    std::string name;
    int paise;
    Item(const std::string& n, int p) : name(n), paise(p) {}
};

int total(const Item* const items[], int n) {
    int sum = 0;
    for (int i = 0; i < n; ++i)
        if (items[i] != nullptr) sum += items[i]->paise;
    return sum;
}

int main() {
    Item* menu[3] = { new Item("Tea", 1000), new Item("Vada", 1500), nullptr };
    std::cout << "Total " << total(menu, 3) << '\n'
              << "pointer array " << sizeof(menu) << " bytes, each object "
              << sizeof(Item) << " bytes (usable " << malloc_usable_size(menu[0]) << ")\n";
    for (Item* p : menu) delete p;            // deleting nullptr is safe

    std::unique_ptr<Item> owned[3];           // releases itself
    owned[0] = std::make_unique<Item>("Tea", 1000);
    std::cout << "unique_ptr array " << sizeof(owned) << " bytes\n";
}
