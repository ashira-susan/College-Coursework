#pragma once
#include "parking/Session.hpp"

namespace parking {

// A rule takes the fee so far and returns the adjusted fee.
class PricingRule {
public:
    virtual ~PricingRule() = default;
    virtual Money apply(const ParkingSession& s, Money fee) const = 0;
};

class PeakSurcharge final : public PricingRule {
public:
    Money apply(const ParkingSession& s, Money fee) const override;
};

class ElectricDiscount final : public PricingRule {
public:
    Money apply(const ParkingSession& s, Money fee) const override;
};

class WeekendDiscount final : public PricingRule {
public:
    Money apply(const ParkingSession& s, Money fee) const override;
};

class PermitWaiver final : public PricingRule {
public:
    Money apply(const ParkingSession& s, Money fee) const override;
};

}  // namespace parking
