// Deliberately wrong: a 32-bit total for the whole city. Built with UBSan.
#include <iostream>

int main() {
    int totalPaise = 0;
    for (int i = 0; i < 1500000; ++i) totalPaise += 1500;
    std::cout << "int total in paise: " << totalPaise << '\n';
}
