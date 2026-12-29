#include "parking/FeeCalculator.hpp"

namespace parking {

FeeCalculator FeeCalculator::original() {
    FeeCalculator c;
    c.rules_.push_back(std::make_unique<PeakSurcharge>());
    return c;
}

FeeCalculator FeeCalculator::extended() {
    FeeCalculator c = original();
    c.rules_.push_back(std::make_unique<ElectricDiscount>());
    c.rules_.push_back(std::make_unique<WeekendDiscount>());
    c.rules_.push_back(std::make_unique<PermitWaiver>());
    return c;
}

Money FeeCalculator::fee(const ParkingSession& s) const {
    Money total = hourlyRate(s.type()).times(s.billableHours());
    for (const auto& rule : rules_) total = rule->apply(s, total);
    return total;
}

}  // namespace parking
