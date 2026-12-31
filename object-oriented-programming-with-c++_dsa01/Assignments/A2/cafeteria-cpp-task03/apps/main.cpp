#include <iostream>
#include "cafeteria/cafeteria.hpp"

using namespace cafeteria;

int main() {
    TokenRegister tokens;
    Order order;
    addItem(order, "Meals", 6000);
    addItem(order, "Masala dosa", 4000);
    addItem(order, "Coffee", 1500);

    std::cout << "Token " << nextToken(tokens, Block::A, 20261230) << '\n';
    printBill(std::cout, order, Discount::Student);
    std::cout << "Combo instead: " << rupees(bill(order, Discount::Combo))
              << "\nCostliest item: " << priciest(order)->name << '\n';
}
