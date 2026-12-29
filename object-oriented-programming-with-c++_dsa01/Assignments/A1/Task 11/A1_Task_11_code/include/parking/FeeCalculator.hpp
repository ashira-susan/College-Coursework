#pragma once
#include <memory>
#include <vector>
#include "parking/PricingRule.hpp"
#include "parking/RateConfig.hpp"

namespace parking {

class FeeCalculator {
public:
    static FeeCalculator original(RateCard rates = defaultRates());
    static FeeCalculator extended(RateCard rates = defaultRates());

    Money fee(const ParkingSession& s) const;

private:
    RateCard rates_ = defaultRates();
    std::vector<std::unique_ptr<PricingRule>> rules_;
};

}  // namespace parking
