#pragma once
#include "parking/FeeCalculator.hpp"
#include "parking/Wallet.hpp"

namespace parking {

// Totals for one day. long long is needed: see apps/evidence.cpp.
class DailyLedger {
public:
    void record(Money fee) { total_ = total_ + fee; ++sessions_; }
    // Combine per-gate ledgers after the gates have finished.
    void merge(const DailyLedger& other) {
        total_ = total_ + other.total_;
        sessions_ += other.sessions_;
    }
    Money total() const { return total_; }
    long long sessions() const { return sessions_; }

private:
    Money total_;
    long long sessions_ = 0;
};

struct ExitResult {
    bool allowed;
    Money fee;
    Money balanceAfter;
};

class ExitGate {
public:
    explicit ExitGate(FeeCalculator calculator)
        : calculator_(std::move(calculator)) {}
    ExitResult process(const ParkingSession& s, Wallet& w, DailyLedger& l) const;

private:
    FeeCalculator calculator_;
};

}  // namespace parking
