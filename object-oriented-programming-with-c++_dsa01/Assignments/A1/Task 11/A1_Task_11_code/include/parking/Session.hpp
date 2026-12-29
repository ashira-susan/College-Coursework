#pragma once
#include "parking/Tariff.hpp"

namespace parking {

// One visit to a parking lot. The constructor rejects impossible values.
class ParkingSession {
public:
    ParkingSession(VehicleType type, int entryMinuteOfDay, int durationMinutes,
                   bool electric = false, bool weekend = false,
                   bool permitHolder = false);

    VehicleType type() const { return type_; }
    int entryHour() const { return entryMinute_ / tariff::kMinutesPerHour; }
    int billableHours() const;   // a part hour counts as a full hour
    bool isPeakEntry() const;
    bool isElectric() const { return electric_; }
    bool isWeekend() const { return weekend_; }
    bool hasPermit() const { return permit_; }

private:
    VehicleType type_;
    int entryMinute_;            // 0..1439
    int durationMinutes_;        // >= 1
    bool electric_, weekend_, permit_;
};

}  // namespace parking
