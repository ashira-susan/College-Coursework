#include "fee.hpp"

#include <stdexcept>

namespace parking {

bool isPeak(int entryHour)
{
    return (entryHour >= 9 && entryHour < 11) ||
           (entryHour >= 18 && entryHour < 21);
}

Quote quote(const Session& s, const PermitRegistry& permits, WeekendPeakRule rule)
{
    const int type{static_cast<int>(s.type)};
    if (type < 0 || type >= static_cast<int>(Vehicle::Count) || s.minutes <= 0 ||
        s.entryHour < 0 || s.entryHour > 23) {
        throw std::invalid_argument{"invalid session"};
    }
    if (permits.covers(s.vehicleId, s.lotId, s.yearMonth)) {
        return {0, Reason::Permit};
    }

    const Paise hours{s.minutes / 60 + (s.minutes % 60 != 0 ? 1 : 0)};
    const Paise base{kRatePerHour[type] * hours};
    const bool weekend{s.day == Day::Sat || s.day == Day::Sun};
    const bool peak{isPeak(s.entryHour)};

    // Exactly one adjustment applies, so the two can never combine.
    if (weekend && (!peak || rule == WeekendPeakRule::DiscountWins)) {
        return {base - base * kWeekendDiscountPercent / 100, Reason::Weekend};
    }
    if (peak) {
        return {base + base * kPeakSurchargePercent / 100, Reason::Peak};
    }
    return {base, Reason::Standard};
}

bool Wallet::pay(Paise charge)
{
    if (charge < 0 || balance_ - charge < kMinBalance) return false;
    balance_ -= charge;
    return true;
}

bool exitGate(Wallet& wallet, const Quote& q)
{
    return q.reason == Reason::Permit || wallet.pay(q.amount);
}

}  // namespace parking
