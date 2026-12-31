// Three blocks issuing tokens at the same time, one thread each.
#include "token_office.hpp"

#include <array>
#include <iostream>
#include <thread>

int main()
{
    std::array<cafe::TokenOffice, 3> offices;   // blocks A, B, C
    std::array<std::thread, 3> counters;
    for (int b{0}; b < 3; ++b) {
        counters[b] = std::thread{[&offices, b] {
            for (int i{0}; i < 1000 * (b + 1); ++i) offices[b].issue(20261230);
        }};
    }
    for (auto& t : counters) t.join();
    for (int b{0}; b < 3; ++b) {
        std::cout << "block " << static_cast<char>('A' + b) << " waiting "
                  << offices[b].waiting() << '\n';
    }
    std::cout << "A next morning: token " << offices[0].issue(20261231) << '\n';
}
