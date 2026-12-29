#include "parking/FeeCalculator.hpp"

namespace parking {

FeeCalculator FeeCalculator::original(RateCard rates) {
    FeeCalculator c;
    c.rates_ = rates;
    c.rules_.push_back(std::make_unique<PeakSurcharge>());
    return c;
}

FeeCalculator FeeCalculator::extended(RateCard rates) {
    FeeCalculator c = original(rates);
    c.rules_.push_back(std::make_unique<ElectricDiscount>());
    c.rules_.push_back(std::make_unique<WeekendDiscount>());
    c.rules_.push_back(std::make_unique<PermitWaiver>());
    return c;
}

Money FeeCalculator::fee(const ParkingSession& s) const {
    // ParkingSession has already rejected unknown vehicle types.
    Money total = rates_.at(static_cast<std::size_t>(s.type()))
                      .times(s.billableHours());
    for (const auto& rule : rules_) total = rule->apply(s, total);
    return total;
}

}  // namespace parking
