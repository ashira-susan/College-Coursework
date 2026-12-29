#include "parking/Session.hpp"
#include <stdexcept>
#include "parking/Expressions.hpp"

namespace parking {

ParkingSession::ParkingSession(VehicleType type, int entryMinuteOfDay,
                               int durationMinutes, bool electric,
                               bool weekend, bool permitHolder)
    : type_(type), entryMinute_(entryMinuteOfDay),
      durationMinutes_(durationMinutes), electric_(electric),
      weekend_(weekend), permit_(permitHolder) {
    hourlyRate(type);  // throws for an unknown vehicle type
    if (entryMinuteOfDay < 0 || entryMinuteOfDay >= tariff::kMinutesPerDay)
        throw std::invalid_argument("entry time must be 0..1439 minutes");
    if (durationMinutes < 1)
        throw std::invalid_argument("duration must be at least 1 minute");
}

int ParkingSession::billableHours() const {
    return expr::billableHours(durationMinutes_);
}

bool ParkingSession::isPeakEntry() const {
    return expr::isPeakHour(entryHour());
}

}  // namespace parking
