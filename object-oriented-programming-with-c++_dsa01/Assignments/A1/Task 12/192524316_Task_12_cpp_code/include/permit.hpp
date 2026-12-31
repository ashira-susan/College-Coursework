#ifndef PERMIT_HPP
#define PERMIT_HPP

#include <string>
#include <unordered_map>

namespace parking {

// One vehicle, one chosen lot, one calendar month (yyyymm).
class Permit {
public:
    Permit(std::string vehicleId, int lotId, int yearMonth);
    bool covers(const std::string& vehicleId, int lotId, int yearMonth) const;
    const std::string& vehicleId() const { return vehicleId_; }
    int yearMonth() const { return yearMonth_; }

private:
    std::string vehicleId_;
    int lotId_;
    int yearMonth_;
};

class PermitRegistry {
public:
    bool add(const Permit& p);   // false if this vehicle already has one that month
    bool covers(const std::string& vehicleId, int lotId, int yearMonth) const;

private:
    std::unordered_map<std::string, Permit> permits_;
};

}  // namespace parking
#endif
