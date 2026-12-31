#include "order.hpp"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <stdexcept>

namespace cafe {
namespace {
std::string rupees(long long paise)
{
    std::ostringstream s;
    s << paise / 100 << '.' << std::setw(2) << std::setfill('0') << paise % 100;
    return s.str();
}
}  // namespace

Order::Order(int token) : token_{token}
{
    if (token <= 0) throw std::invalid_argument{"token starts at 1"};
}

bool Order::addItem(const MenuItem& item)
{
    if (count_ >= kMaxItems) return false;   // the one place for this rule
    items_[static_cast<std::size_t>(count_)] = item;
    ++count_;
    return true;
}

const MenuItem& Order::item(int index) const
{
    if (index < 0 || index >= count_) throw std::out_of_range{"no such item"};
    return *items_[static_cast<std::size_t>(index)];
}

long long Order::total() const
{
    long long sum{0};
    for (int i{0}; i < count_; ++i) sum += item(i).pricePaise();
    return sum;
}

long long Order::gst() const { return (total() * kGstPercent + 50) / 100; }

void Order::print(std::ostream& out) const
{
    out << "Token " << token_ << '\n';
    for (int i{0}; i < count_; ++i) {
        out << "  " << std::left << std::setw(16) << item(i).name()
            << std::right << std::setw(9) << rupees(item(i).pricePaise()) << '\n';
    }
    out << "  " << std::left << std::setw(16) << "Subtotal"
        << std::right << std::setw(9) << rupees(total()) << '\n'
        << "  " << std::left << std::setw(16) << "GST 5%"
        << std::right << std::setw(9) << rupees(gst()) << '\n'
        << "  " << std::left << std::setw(16) << "Total"
        << std::right << std::setw(9) << rupees(total() + gst()) << '\n';
}

}  // namespace cafe
