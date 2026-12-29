#include "parking/ExitGate.hpp"

namespace parking {

ExitResult ExitGate::process(const ParkingSession& s, Wallet& w,
                             DailyLedger& l) const {
    const Money fee = calculator_.fee(s);
    const bool allowed = w.tryPay(fee);
    if (allowed) l.record(fee);
    return {allowed, fee, w.balance()};
}

}  // namespace parking
