#include <iostream>

#include "cafeteria/array_order.hpp"
#include "cafeteria/cafeteria.hpp"

using namespace cafeteria;

int main() {
    arrays::CounterOrder order;
    const long long prices[] = {2000, 4500, 1500, 3000, 500, 2500, -100};
    for (long long p : prices) {
        const arrays::AddResult r = order.addItem(p);
        std::cout << "add " << p << " -> " << arrays::describe(r)
                  << " (size " << order.size() << ")\n";
    }
    std::cout << "subtotal " << order.subtotalPaise()
              << " paise, with GST " << billPaise(order.subtotalPaise())
              << " paise\n";

    arrays::CounterOrder copy;
    copy = order;                       // copies all slots and the count
    arrays::CounterOrder fresh;
    order = fresh;                      // overwrite the source
    std::cout << "after overwriting source: source size " << order.size()
              << ", copy size " << copy.size()
              << ", copy subtotal " << copy.subtotalPaise() << '\n';
}
