#ifndef MENU_ITEM_HPP
#define MENU_ITEM_HPP

#include <string>

namespace cafe {

class MenuItem {
public:
    MenuItem(std::string name, long long pricePaise);   // defined in .cpp

    // Defined inside the class: implicitly inline. Both are const.
    const std::string& name() const { return name_; }
    long long pricePaise() const { return pricePaise_; }

    void setPrice(long long pricePaise);                // keeps the rule

private:
    std::string name_;
    long long pricePaise_;
};

}  // namespace cafe
#endif
