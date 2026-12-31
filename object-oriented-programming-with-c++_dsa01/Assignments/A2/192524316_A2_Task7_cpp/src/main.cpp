#include "order.hpp"

#include <iostream>

int main()
{
    using cafe::MenuItem;
    using cafe::Order;

    const MenuItem dosa{"Masala dosa", 6000};
    const MenuItem coffee{"Filter coffee", 1500};
    const MenuItem vada{"Vada", 2500};

    Order order{1};
    order.addItem(dosa);
    order.addItem(dosa);
    order.addItem(coffee);
    order.addItem(vada);
    order.print(std::cout);

    std::cout << "5th add: " << std::boolalpha << order.addItem(coffee) << '\n'
              << "6th add: " << order.addItem(vada) << '\n'
              << "count  : " << order.count() << '\n';

    Order small{2};
    small.addItem(coffee);
    std::cout << "order 1 costs more than order 2: "
              << order.costsMoreThan(small) << '\n';
}
