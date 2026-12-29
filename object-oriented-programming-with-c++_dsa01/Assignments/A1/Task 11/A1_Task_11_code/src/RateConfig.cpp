#include "parking/RateConfig.hpp"
#include <stdexcept>
#include "parking/InputParser.hpp"

namespace parking::config {

std::map<std::string, Money> parseRates(std::istream& in) {
    std::map<std::string, Money> rates;
    std::string line;
    for (int number = 1; std::getline(in, line); ++number) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line.front() == '#') continue;
        const auto fail = [number](const char* why) {
            throw std::runtime_error("line " + std::to_string(number) + ": " + why);
        };
        const auto eq = line.find('=');
        if (eq == std::string::npos || eq == 0) fail("expected name=rupees");
        const auto amount =
            input::parseAmount(std::string_view(line).substr(eq + 1));
        if (!amount) fail("bad amount");
        if (amount->paise() > kMaxRatePaise) fail("rate above limit");
        if (!rates.emplace(line.substr(0, eq), *amount).second)
            fail("duplicate name");
    }
    if (in.bad()) throw std::runtime_error("read error");
    return rates;
}

RateCard loadRateCard(std::istream& in) {
    const auto rates = parseRates(in);
    if (rates.size() != 3 || !rates.count("two-wheeler") ||
        !rates.count("car") || !rates.count("bus"))
        throw std::runtime_error("need exactly two-wheeler, car and bus");
    return {rates.at("two-wheeler"), rates.at("car"), rates.at("bus")};
}

}  // namespace parking::config
