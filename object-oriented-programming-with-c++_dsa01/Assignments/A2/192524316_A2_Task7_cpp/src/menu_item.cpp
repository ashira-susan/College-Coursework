#include "menu_item.hpp"

#include <stdexcept>
#include <utility>

namespace cafe {

MenuItem::MenuItem(std::string name, long long pricePaise)
    : name_{std::move(name)}, pricePaise_{0}
{
    if (name_.empty()) throw std::invalid_argument{"item needs a name"};
    setPrice(pricePaise);
}

void MenuItem::setPrice(long long pricePaise)
{
    if (pricePaise < 0) throw std::invalid_argument{"price cannot be negative"};
    pricePaise_ = pricePaise;
}

}  // namespace cafe
