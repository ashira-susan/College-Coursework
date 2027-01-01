#include <iostream>

#include "cafeteria/cafeteria.hpp"
#include "cafeteria/discount_rule.hpp"

using namespace cafeteria;

int main() {
    TokenRegister tokens;
    const int today = 20261231, tomorrow = 20270101;
    for (int i = 1; i <= 3; ++i)
        std::cout << "block A order " << i << ": token "
                  << nextToken(tokens, Block::A, today) << '\n';
    std::cout << "block B first order: token " << nextToken(tokens, Block::B, today) << '\n';
    std::cout << "next morning, block A: token " << nextToken(tokens, Block::A, tomorrow) << '\n';

    Order pre(Channel::Preorder);
    int accepted = 0;
    for (int i = 0; i < 20; ++i) accepted += addItem(pre, "item", 1000) ? 1 : 0;
    std::cout << "pre-order of 20: accepted " << accepted
              << ", subtotal " << pre.subtotalPaise() << '\n'
              << "21st item accepted? " << std::boolalpha << addItem(pre, "item", 1000) << '\n';

    std::cout << "student bill on 11500: " << billPaise(11500, chooseDiscount(true, false)) << '\n'
              << "combo bill on 11500: " << billPaise(11500, chooseDiscount(false, true)) << '\n'
              << "student + combo on 11500: " << billPaise(11500, chooseDiscount(true, true)) << '\n'
              << "student, GST 12%: " << billPaise(11500, Discount::Student, 12) << '\n'
              << "sizeof(Order) " << sizeof(Order)
              << ", sizeof(TokenRegister) " << sizeof(TokenRegister) << '\n';
}
