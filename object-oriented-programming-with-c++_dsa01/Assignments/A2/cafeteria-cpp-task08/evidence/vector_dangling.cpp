// DELIBERATELY WRONG: keeps a reference across a reallocation.
#include <iostream>
#include <vector>

int main() {
    std::vector<int> prices = {4500, 12000, 8000, 6000};
    prices.shrink_to_fit();
    int& top = prices[1];
    prices.push_back(1500);  // capacity exceeded: storage moves
    top -= 1000;             // writes into freed memory
    std::cout << prices[1] << '\n';
}
