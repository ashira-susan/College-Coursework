#include "permit.hpp"

#include <utility>

namespace parking {
namespace {
std::string key(const std::string& id, int yearMonth)
{
    return id + '|' + std::to_string(yearMonth);
}
}  // namespace

Permit::Permit(std::string vehicleId, int lotId, int yearMonth)
    : vehicleId_{std::move(vehicleId)}, lotId_{lotId}, yearMonth_{yearMonth}
{
}

bool Permit::covers(const std::string& vehicleId, int lotId, int yearMonth) const
{
    return vehicleId == vehicleId_ && lotId == lotId_ && yearMonth == yearMonth_;
}

bool PermitRegistry::add(const Permit& p)
{
    return permits_.emplace(key(p.vehicleId(), p.yearMonth()), p).second;
}

bool PermitRegistry::covers(const std::string& vehicleId, int lotId,
                            int yearMonth) const
{
    const auto it = permits_.find(key(vehicleId, yearMonth));
    return it != permits_.end() && it->second.covers(vehicleId, lotId, yearMonth);
}

}  // namespace parking
