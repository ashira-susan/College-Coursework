#define main menu_main
#include "../apps/menu_array.cpp"
#undef main

#include <sstream>

static int passed = 0, failed = 0;
static void check(bool ok, const char* name) {
    if (ok) ++passed;
    else { ++failed; std::cout << "FAIL " << name << '\n'; }
}

int main() {
    std::ostringstream out;
    std::streambuf* old = std::cout.rdbuf(out.rdbuf());
    menu_main();
    std::cout.rdbuf(old);
    check(out.str() == "Tea 1000\nVada 1500\nnone 0\nTotal 2500\n", "expected output");

    const Item menu[3] = { Item("Tea", 1000), Item("Vada", 1500) };
    check(total(menu, 0) == 0, "no items");
    check(total(menu, 1) == 1000, "one item");
    check(total(menu, 2) == 2500, "two items");
    check(total(menu, 3) == 2500, "default adds zero");
    check(menu[2].price() == 0, "default price");

    const Item blank[20];
    check(total(blank, 20) == 0, "twenty defaults");

    std::cout << "menu_tests: " << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
