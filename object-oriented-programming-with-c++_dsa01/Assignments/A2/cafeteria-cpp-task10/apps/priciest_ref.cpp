// Task 3: the completed code.
#include <iostream>

constexpr int N = 4;

// Precondition: n >= 1. On a tie the first largest element is returned.
int& priciest(int prices[], int n)
{
    int best = 0;
    for (int i = 1; i < n; ++i)
        if (prices[i] > prices[best]) best = i;
    return prices[best];  // refers to the caller's element, not a copy
}

int main()
{
    int prices[N] = {4500, 12000, 8000, 6000};
    priciest(prices, N) -= 1000;  // Rs 10 off the costliest item, in place
    for (int p : prices) std::cout << p << ' ';
    std::cout << '\n';
    return 0;
}
