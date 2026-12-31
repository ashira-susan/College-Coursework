#include <stdexcept>
#include "cafeteria/cafeteria.hpp"

namespace cafeteria {

int TokenRegister::issue(Block block, int day) {
    Series& s = series_.at(static_cast<std::size_t>(block));
    if (day < s.day)  // a clock set backwards would repeat tokens
        throw std::invalid_argument("day is earlier than the last token");
    if (day > s.day) s = {day, 0};
    return ++s.last;
}

int nextToken(TokenRegister& tokens, Block block, int day) {
    return tokens.issue(block, day);
}

}  // namespace cafeteria
