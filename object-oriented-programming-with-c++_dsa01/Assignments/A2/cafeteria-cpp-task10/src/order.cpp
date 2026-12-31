#include "cafeteria/cafeteria.hpp"

namespace cafeteria {

bool Order::add(const Item& item) {
    if (items_.size() >= limit_ || item.name.empty() || item.pricePaise <= 0 ||
        item.pricePaise > kMaxPricePaise)
        return false;
    items_.push_back(item);
    return true;
}

long long Order::subtotalPaise() const {
    long long total = 0;
    for (const Item& i : items_) total += i.pricePaise;
    return total;
}

bool addItem(Order& order, const std::string& name, long long pricePaise) {
    return order.add({name, pricePaise});
}

const Item* priciest(const Order& order) {
    const Item* best = nullptr;
    for (std::size_t i = 0; i < order.size(); ++i)
        if (!best || order.item(i).pricePaise > best->pricePaise)
            best = &order.item(i);
    return best;
}

bool costlier(const Order& first, const Order& second) {
    return first.subtotalPaise() > second.subtotalPaise();
}

}  // namespace cafeteria
