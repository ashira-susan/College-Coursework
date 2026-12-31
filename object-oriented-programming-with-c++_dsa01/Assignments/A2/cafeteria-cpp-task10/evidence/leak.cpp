#include <string>
struct Item { std::string name; int paise; };
int main() {
    Item* menu[2] = { new Item{"Tea", 1000}, new Item{"Vada", 1500} };
    delete menu[0];        // menu[1] is never released
    menu[1] = nullptr;
}
