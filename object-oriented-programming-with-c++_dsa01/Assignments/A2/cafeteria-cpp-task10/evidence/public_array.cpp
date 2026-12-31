#include <iostream>

struct Order {
    long long items[5]{};     // public, as in the first version
    int count = 0;
};

int main(int argc, char**) {
    Order order;
    order.items[argc + 6] = 999;   // index 7 at run time
    std::cout << "wrote past the end; count = " << order.count << '\n';
}
