// DELIBERATELY WRONG: returns a reference to a local variable.
#include <iostream>

int& priciestBad(const int prices[], int n) {
    int best = prices[0];
    for (int i = 1; i < n; ++i)
        if (prices[i] > best) best = prices[i];
    return best;  // best is destroyed when the function returns
}

int main() {
    const int prices[] = {4500, 12000, 8000, 6000};
    int& r = priciestBad(prices, 4);
    std::cout << r << '\n';  // undefined behaviour
}
