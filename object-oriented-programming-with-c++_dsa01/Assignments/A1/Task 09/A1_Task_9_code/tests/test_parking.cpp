#include <climits>
#include <iostream>
#include <stdexcept>
#include "parking/ExitGate.hpp"

using namespace parking;

static int passed = 0, failed = 0;
#define CHECK(cond)                                                   \
    do {                                                              \
        if (cond) ++passed;                                           \
        else { ++failed; std::cerr << "FAIL line " << __LINE__ << ": " \
                                   << #cond << '\n'; }                \
    } while (0)

template <typename F>
bool throwsError(F f) {
    try { f(); } catch (const std::exception&) { return true; }
    return false;
}

static void peakBoundaries() {
    const int peak[] = {9 * 60, 10 * 60 + 59, 18 * 60, 20 * 60 + 59};
    const int off[] = {8 * 60 + 59, 11 * 60, 17 * 60 + 59, 21 * 60};
    for (int m : peak) CHECK(ParkingSession(VehicleType::Car, m, 60).isPeakEntry());
    for (int m : off) CHECK(!ParkingSession(VehicleType::Car, m, 60).isPeakEntry());
}

static void partHours() {
    const int minutes[] = {1, 59, 60, 61, 120, 121};
    const int hours[] = {1, 1, 1, 2, 2, 3};
    for (int i = 0; i < 6; ++i)
        CHECK(ParkingSession(VehicleType::Car, 0, minutes[i]).billableHours() ==
              hours[i]);
}

// Every entry minute x vehicle x 1..24 h, against an independent oracle.
static void exhaustiveFees() {
    const FeeCalculator original = FeeCalculator::original();
    const FeeCalculator extended = FeeCalculator::extended();
    const VehicleType types[] = {VehicleType::TwoWheeler, VehicleType::Car,
                                 VehicleType::Bus};
    const long long offPeak[] = {1500, 3000, 6000};
    const long long peak[] = {1875, 3750, 7500};
    long long wrong = 0;
    for (int t = 0; t < 3; ++t)
        for (int m = 0; m < 1440; ++m)
            for (int h = 1; h <= 24; ++h) {
                const ParkingSession s(types[t], m, h * 60);
                const bool isPeak = (m >= 540 && m < 660) || (m >= 1080 && m < 1260);
                const long long want = (isPeak ? peak[t] : offPeak[t]) * h;
                if (original.fee(s).paise() != want) ++wrong;
                if (extended.fee(s).paise() != want) ++wrong;  // regression
            }
    CHECK(wrong == 0);
}

static void walletRules() {
    Wallet exact(Money::fromRupees(130));
    CHECK(exact.tryPay(Money::fromRupees(30)));           // leaves Rs 100.00
    CHECK(exact.balance() == Money::fromRupees(100));

    Wallet shortByOnePaisa(Money::fromPaise(12999));
    CHECK(!shortByOnePaisa.tryPay(Money::fromRupees(30)));
    CHECK(shortByOnePaisa.balance() == Money::fromPaise(12999));

    Wallet poor(Money::fromRupees(10));
    CHECK(!poor.tryPay(Money::fromRupees(60)));
    CHECK(poor.balance() >= Money{});
}

static void extensionRules() {
    const FeeCalculator c = FeeCalculator::extended();
    // Peak two-wheeler 1875 -> weekend 10% = 187.5, rounds to 188 -> 1687
    CHECK(c.fee({VehicleType::TwoWheeler, 540, 60, false, true}).paise() == 1687);
    // Peak car EV: 3750 - 750 = 3000
    CHECK(c.fee({VehicleType::Car, 540, 60, true}).paise() == 3000);
    // EV + weekend: 3750 -> 3000 -> 2700
    CHECK(c.fee({VehicleType::Car, 540, 60, true, true}).paise() == 2700);
    CHECK(c.fee({VehicleType::Bus, 540, 600, false, false, true}) == Money{});
}

static void invalidInput() {
    CHECK(throwsError([] { ParkingSession(VehicleType::Car, -1, 60); }));
    CHECK(throwsError([] { ParkingSession(VehicleType::Car, 1440, 60); }));
    CHECK(throwsError([] { ParkingSession(VehicleType::Car, 0, 0); }));
    CHECK(throwsError([] { Wallet w(Money::fromPaise(-1)); }));
    CHECK(throwsError([] { Money::fromPaise(LLONG_MAX) + Money::fromPaise(1); }));
}

static void cityScaleLedger() {
    DailyLedger l;
    for (int i = 0; i < 1500000; ++i) l.record(Money::fromPaise(7500));
    CHECK(l.total().paise() == 11250000000LL);   // beyond INT_MAX
    CHECK(l.sessions() == 1500000);
}

int main() {
    peakBoundaries();
    partHours();
    exhaustiveFees();
    walletRules();
    extensionRules();
    invalidInput();
    cityScaleLedger();
    std::cout << passed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
