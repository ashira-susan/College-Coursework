#include "parking/PricingRule.hpp"

namespace parking {

Money PeakSurcharge::apply(const ParkingSession& s, Money fee) const {
    return s.isPeakEntry() ? fee + fee.percent(tariff::kPeakSurchargePercent)
                           : fee;
}

Money ElectricDiscount::apply(const ParkingSession& s, Money fee) const {
    return s.isElectric() ? fee - fee.percent(tariff::kElectricDiscountPercent)
                          : fee;
}

Money WeekendDiscount::apply(const ParkingSession& s, Money fee) const {
    return s.isWeekend() ? fee - fee.percent(tariff::kWeekendDiscountPercent)
                         : fee;
}

Money PermitWaiver::apply(const ParkingSession& s, Money fee) const {
    return s.hasPermit() ? Money{} : fee;
}

}  // namespace parking
