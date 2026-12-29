#pragma once
#include <memory>
#include <vector>
#include "parking/PricingRule.hpp"

namespace parking {

class FeeCalculator {
public:
    static FeeCalculator original();   // peak surcharge only
    static FeeCalculator extended();   // plus EV, weekend and permit rules

    Money fee(const ParkingSession& s) const;

private:
    std::vector<std::unique_ptr<PricingRule>> rules_;
};

}  // namespace parking
