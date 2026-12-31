#include "fee.hpp"
#include "original.hpp"

#include <iostream>

using namespace parking;

namespace {
int total{0}, failures{0};

void check(bool ok, const char* name)
{
    ++total;
    if (!ok) { ++failures; std::cout << "FAIL " << name << '\n'; }
}
void group(const char* name, int before)
{
    std::cout << name << ": " << total - before << " checks\n";
}
}  // namespace

int main()
{
    PermitRegistry none;
    int before{total};
    // Rows: two-wheeler, car, bus, electric. One hour each, worked by hand.
    const Paise expected[4][4]{{1500, 1875, 1275, 1875},
                               {3000, 3750, 2550, 3750},
                               {6000, 7500, 5100, 7500},
                               {2000, 2500, 1700, 2500}};
    for (int v{0}; v < 4; ++v) {
        Session s{"X", static_cast<Vehicle>(v), 1, 202612, Day::Tue, 12, 60};
        check(quote(s, none).amount == expected[v][0], "weekday off-peak");
        s.entryHour = 9;
        check(quote(s, none).amount == expected[v][1], "weekday peak");
        s.day = Day::Sat;
        check(quote(s, none).amount == expected[v][3], "weekend peak");
        s.entryHour = 12;
        check(quote(s, none).amount == expected[v][2], "weekend off-peak");
    }
    group("Price matrix", before);

    before = total;   // old and new must agree on every old weekday case
    for (int v{0}; v < 3; ++v)
        for (int hour{0}; hour < 24; ++hour)
            for (int h{1}; h <= 24; ++h) {
                const Session s{"X", static_cast<Vehicle>(v), 1, 202612, Day::Wed, hour, h * 60};
                check(quote(s, none).amount ==
                          original::fee(static_cast<original::Vehicle>(v), h, isPeak(hour)),
                      "regression");
            }
    group("Regression", before);

    before = total;
    PermitRegistry reg;
    check(reg.add({"TN01", 7, 202612}), "add permit");
    check(!reg.add({"TN01", 8, 202612}), "second lot same month refused");
    const Session own{"TN01", Vehicle::Car, 7, 202612, Day::Sat, 9, 600};
    check(quote(own, reg).amount == 0, "own lot free");
    Session s{own};
    s.lotId = 8;
    check(quote(s, reg).amount > 0, "other lot charged");
    s = own; s.yearMonth = 202701;
    check(quote(s, reg).amount > 0, "expired month charged");
    s = own; s.vehicleId = "TN02";
    check(quote(s, reg).amount > 0, "other vehicle charged");
    Wallet low{5000};
    check(exitGate(low, quote(own, reg)) && low.balance() == 5000, "permit, low wallet");
    group("Permit", before);

    before = total;
    Session w{"X", Vehicle::Car, 1, 202612, Day::Sun, 9, 180};
    check(quote(w, none).amount == 11250, "surcharge wins");
    check(quote(w, none, WeekendPeakRule::DiscountWins).amount == 7650, "discount wins");
    w.entryHour = 11;
    check(quote(w, none).amount == 7650, "11 AM is off-peak");
    w.entryHour = 21;
    check(quote(w, none).amount == 7650, "9 PM is off-peak");
    Wallet exact{17650};
    check(exitGate(exact, quote(w, none)) && exact.balance() == 10000, "exactly Rs 100 left");
    Wallet shortBy1{17649};
    check(!exitGate(shortBy1, quote(w, none)) && shortBy1.balance() == 17649, "1 paisa short");
    group("Policy and boundary", before);

    std::cout << total - failures << '/' << total << " passed\n";
    return failures == 0 ? 0 : 1;
}
