// Time to load z rates from text held in memory (median of 7 runs).
#include <algorithm>
#include <chrono>
#include <iostream>
#include <sstream>
#include <vector>
#include "parking/RateConfig.hpp"

int main() {
    for (int z : {3, 30, 300, 3000, 30000, 300000}) {
        std::string text;
        for (int i = 0; i < z; ++i)
            text += "rate" + std::to_string(i) + "=30.00\n";
        std::vector<double> us;
        std::size_t loaded = 0;
        for (int run = 0; run < 7; ++run) {
            std::istringstream in(text);
            const auto a = std::chrono::steady_clock::now();
            loaded = parking::config::parseRates(in).size();
            const auto b = std::chrono::steady_clock::now();
            us.push_back(std::chrono::duration<double, std::micro>(b - a).count());
        }
        std::sort(us.begin(), us.end());
        std::cout << z << ' ' << loaded << ' ' << us[3] << " us, "
                  << text.size() << " bytes of text\n";
    }
}
