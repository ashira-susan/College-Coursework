#include "parking/Session.hpp"
#include <stdexcept>

namespace parking {

ParkingSession::ParkingSession(VehicleType type, int entryMinuteOfDay,
                               int durationMinutes, bool electric,
                               bool weekend, bool permitHolder)
    : type_(type), entryMinute_(entryMinuteOfDay),
      durationMinutes_(durationMinutes), electric_(electric),
      weekend_(weekend), permit_(permitHolder) {
    if (entryMinuteOfDay < 0 || entryMinuteOfDay >= 24 * 60)
        throw std::invalid_argument("entry time must be 0..1439 minutes");
    if (durationMinutes < 1)
        throw std::invalid_argument("duration must be at least 1 minute");
}

int ParkingSession::billableHours() const {
    // Written without (d + 59) / 60, which could overflow near INT_MAX.
    return durationMinutes_ / 60 + (durationMinutes_ % 60 != 0 ? 1 : 0);
}

bool ParkingSession::isPeakEntry() const {
    const int h = entryHour();
    return (h >= tariff::kMorningStart && h < tariff::kMorningEnd) ||
           (h >= tariff::kEveningStart && h < tariff::kEveningEnd);
}

}  // namespace parking
