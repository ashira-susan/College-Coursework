#include <iostream>
#include <string>

class Item {
    std::string name;
public:
    Item() : name("none") { std::cout << "construct " << name << " (default)\n"; }
    explicit Item(const std::string& n) : name(n) { std::cout << "construct " << name << '\n'; }
    Item(const Item& o) : name(o.name) { std::cout << "copy " << name << '\n'; }
    ~Item() { std::cout << "destroy " << name << '\n'; }
};

int main() {
    Item menu[3] = { Item("Tea"), Item("Vada") };
    std::cout << "-- end of scope --\n";
}
