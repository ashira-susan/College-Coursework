// Table-driven tests. Adding a boundary case means adding one row.
#include <chrono>
#include <iostream>
#include <stdexcept>
#include "parking/ExitGate.hpp"
#include "parking/InputParser.hpp"

using namespace parking;
using V = VehicleType;

struct FeeCase {
    const char* id;
    const char* what;
    V type;
    int hour, minute, stay;
    long long balance, fee;   // paise
    bool exit;
    long long after;          // paise
};

static constexpr FeeCase kFeeCases[] = {
    {"T01", "Two-wheeler, off-peak", V::TwoWheeler, 14, 0, 60, 50000, 1500, true, 48500},
    {"T02", "Two-wheeler, peak", V::TwoWheeler, 19, 0, 60, 50000, 1875, true, 48125},
    {"T03", "Car, off-peak", V::Car, 14, 0, 60, 50000, 3000, true, 47000},
    {"T04", "Car, peak", V::Car, 10, 0, 60, 50000, 3750, true, 46250},
    {"T05", "Bus, off-peak", V::Bus, 14, 0, 60, 50000, 6000, true, 44000},
    {"T06", "Bus, peak", V::Bus, 19, 0, 60, 50000, 7500, true, 42500},
    {"T07", "Entry 08:59", V::Car, 8, 59, 60, 50000, 3000, true, 47000},
    {"T08", "Entry 09:00", V::Car, 9, 0, 60, 50000, 3750, true, 46250},
    {"T09", "Entry 10:59", V::Car, 10, 59, 60, 50000, 3750, true, 46250},
    {"T10", "Entry 11:00", V::Car, 11, 0, 60, 50000, 3000, true, 47000},
    {"T11", "Entry 17:59", V::Car, 17, 59, 60, 50000, 3000, true, 47000},
    {"T12", "Entry 18:00", V::Car, 18, 0, 60, 50000, 3750, true, 46250},
    {"T13", "Entry 20:59", V::Car, 20, 59, 60, 50000, 3750, true, 46250},
    {"T14", "Entry 21:00", V::Car, 21, 0, 60, 50000, 3000, true, 47000},
    {"T15", "Parked 60 min", V::Car, 14, 0, 60, 50000, 3000, true, 47000},
    {"T16", "Parked 61 min", V::Car, 14, 0, 61, 50000, 6000, true, 44000},
    {"T17", "Leaves exactly Rs 100", V::Car, 14, 0, 60, 13000, 3000, true, 10000},
    {"T18", "One paisa short", V::Car, 14, 0, 60, 12999, 3000, false, 12999},
};

enum class Field { Vehicle, Hour, Recharge, Cast };
struct BadCase {
    const char* id;
    Field field;
    const char* text;
};

static constexpr BadCase kBadCases[] = {
    {"I01", Field::Vehicle, "truck"}, {"I02", Field::Vehicle, ""},
    {"I03", Field::Cast, "99"},       {"I04", Field::Recharge, "-50"},
    {"I05", Field::Recharge, "0"},    {"I06", Field::Recharge, "10.005"},
    {"I07", Field::Hour, "abc"},      {"I08", Field::Hour, "9am"},
    {"I09", Field::Hour, "9.5"},      {"I10", Field::Hour, "24"},
    {"I11", Field::Hour, "-1"},
};

static bool rejected(const BadCase& c) {
    switch (c.field) {
        case Field::Vehicle:  return !input::parseVehicle(c.text);
        case Field::Hour:     return !input::parseHour(c.text);
        case Field::Recharge: return !input::parseAmount(c.text);
        case Field::Cast:
            try {
                ParkingSession(static_cast<V>(99), 540, 60);
            } catch (const std::invalid_argument&) {
                return true;
            }
            return false;
    }
    return false;
}

int main() {
    const ExitGate gate(FeeCalculator::original());
    int passed = 0, failed = 0;
    auto tally = [&](bool ok) { ok ? ++passed : ++failed; return ok ? "PASS" : "FAIL"; };

    std::cout << "FEE|id|case|expected fee|actual fee|expected|actual|result\n";
    for (const FeeCase& c : kFeeCases) {
        Wallet w(Money::fromPaise(c.balance));
        DailyLedger l;
        const ExitResult r =
            gate.process({c.type, c.hour * 60 + c.minute, c.stay}, w, l);
        const bool ok = r.fee.paise() == c.fee && r.allowed == c.exit &&
                        r.balanceAfter.paise() == c.after;
        std::cout << "FEE|" << c.id << '|' << c.what << '|'
                  << Money::fromPaise(c.fee).str() << '|' << r.fee.str() << '|'
                  << (c.exit ? "Exit, " : "Blocked, ") << Money::fromPaise(c.after).str()
                  << '|' << (r.allowed ? "Exit, " : "Blocked, ")
                  << r.balanceAfter.str() << '|' << tally(ok) << '\n';
    }

    for (const BadCase& c : kBadCases) {
        const bool ok = rejected(c);
        std::cout << "BAD|" << c.id << '|' << static_cast<int>(c.field) << '|'
                  << c.text << '|' << (ok ? "Rejected" : "Accepted") << '|'
                  << tally(ok) << '\n';
    }
    // Negative recharge passed straight to the object, bypassing the parser.
    {
        Wallet w(Money::fromRupees(200));
        bool threw = false;
        try { w.topUp(Money::fromRupees(-50)); }
        catch (const std::invalid_argument&) { threw = true; }
        std::cout << "DIRECT|topUp(-50)|" << tally(threw && w.balance() == Money::fromRupees(200)) << '\n';
    }

    // Five sessions, one wallet. Total worked by hand: Rs 401.25.
    Wallet wallet(Money::fromRupees(600));
    DailyLedger ledger;
    const ParkingSession five[] = {
        {V::TwoWheeler, 9 * 60, 60}, {V::Car, 11 * 60, 61},
        {V::Bus, 18 * 60, 135},      {V::Car, 20 * 60 + 59, 30},
        {V::Bus, 21 * 60, 60}};
    for (const auto& s : five) {
        const ExitResult r = gate.process(s, wallet, ledger);
        std::cout << "FIVE|" << r.fee.str() << '|' << r.balanceAfter.str() << '\n';
    }
    std::cout << "TOTAL|" << ledger.total().str() << '|'
              << tally(ledger.total() == Money::fromPaise(40125) &&
                       wallet.balance() == Money::fromPaise(19875)) << '\n';

    // Linear growth: time t evaluations by cycling through the table.
    const FeeCalculator calc = FeeCalculator::original();
    for (int t : {2000, 100000, 1500000}) {
        long long sum = 0;
        const auto a = std::chrono::steady_clock::now();
        for (int i = 0; i < t; ++i) {
            const FeeCase& c = kFeeCases[i % std::size(kFeeCases)];
            sum += calc.fee({c.type, c.hour * 60 + c.minute, c.stay}).paise();
        }
        const auto b = std::chrono::steady_clock::now();
        std::cout << "TIME|" << t << '|'
                  << std::chrono::duration<double, std::milli>(b - a).count()
                  << " ms|" << sum << '\n';
    }
    std::cout << "SIZE|" << sizeof(FeeCase) << '|' << std::size(kFeeCases) << '|'
              << sizeof(kFeeCases) << '\n';
    std::cout << passed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
