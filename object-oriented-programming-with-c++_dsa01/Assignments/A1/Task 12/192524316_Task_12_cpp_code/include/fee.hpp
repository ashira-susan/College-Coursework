#ifndef FEE_HPP
#define FEE_HPP

#include "permit.hpp"
#include "rates.hpp"

#include <string>

namespace parking {

enum class Day { Mon, Tue, Wed, Thu, Fri, Sat, Sun };

struct Session {
    std::string vehicleId;
    Vehicle type;
    int lotId;
    int yearMonth;
    Day day;          // day of entry
    int entryHour;    // 0..23
    int minutes;
};

// What happens to a weekend session that also starts in peak hours.
enum class WeekendPeakRule { SurchargeWins, DiscountWins };

enum class Reason { Standard, Peak, Weekend, Permit };

struct Quote {
    Paise amount;
    Reason reason;
};

bool isPeak(int entryHour);
Quote quote(const Session& s, const PermitRegistry& permits,
            WeekendPeakRule rule = WeekendPeakRule::SurchargeWins);

class Wallet {
public:
    explicit Wallet(Paise opening) : balance_{opening} {}
    bool pay(Paise charge);
    Paise balance() const { return balance_; }

private:
    Paise balance_;
};

// Gate decision: a permit exit deducts nothing and is never blocked.
bool exitGate(Wallet& wallet, const Quote& q);

}  // namespace parking
#endif
