// Design Challenge: one discount only, 20 items, a daily token series per block.
#include "billing.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

enum class Block { A, B, C };

class TokenSeries {
public:
    int next(Block block, int yyyymmdd)
    {
        State& s{state_[static_cast<std::size_t>(block)]};
        if (s.date != yyyymmdd) s = {yyyymmdd, 0};   // new day restarts at 1
        return ++s.last;
    }

private:
    struct State { int date{0}; int last{0}; };
    std::array<State, 3> state_{};
};

long long preOrderBill(const std::vector<long long>& prices, int studentPercent = 0,
                       int comboPercent = 0)
{
    long long base{0};
    for (const long long p : prices) base += p;
    // Never added together: only the larger one is used.
    return cafe::billWithDiscount(base, std::max(studentPercent, comboPercent));
}

int main()
{
    const std::vector<long long> order(20, 1000);   // 20 items of Rs 10
    std::cout << "no discount " << preOrderBill(order) << '\n'
              << "student 10  " << preOrderBill(order, 10) << '\n'
              << "both 10, 15 " << preOrderBill(order, 10, 15) << '\n';

    TokenSeries t;
    std::cout << "A " << t.next(Block::A, 20261230);
    std::cout << ", A " << t.next(Block::A, 20261230);
    std::cout << ", B " << t.next(Block::B, 20261230);
    std::cout << ", A next day " << t.next(Block::A, 20261231) << '\n';
}
