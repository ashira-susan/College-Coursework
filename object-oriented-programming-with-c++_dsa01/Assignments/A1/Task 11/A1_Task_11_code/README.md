# City Smart-Parking Wallet System (DSA0116, C++17)

## Build and run
    make            # builds parking_demo, parking_tests, evidence
    make test       # runs the validation suite
    ./parking_demo
    ./procedural    # Task 7 procedural version
    ./object_oriented   # Task 7 class-based version
    make access_compare.s   # Task 7 public vs private assembly
    ./gate          # Task 9 interactive exit gate
    ./case_tests    # Task 9 table-driven tests
    ./macro_compare # Task 2 macros versus typed constants
    ./city_sim      # Task 11 full-day simulation (Linux/macOS)
    ./config_bench  # Task 11 rate-file load timing
    make race_demo race_safe ledger_race ledger_safe   # Task 11 ThreadSanitizer experiment
    ./predict       # Task 5 predict-the-output program
    ./expressions   # Task 5 traps, increments, / and %, lookup timing
    ./evidence      # sizeof, <climits>, conversion, drift and timing output
    make overflow_demo && ./overflow_demo   # shows the int overflow (UBSan)

CMake: `cmake -S . -B build && cmake --build build && ctest --test-dir build`

Requires GCC or Clang (the overflow checks use `__builtin_*_overflow`).

## Layout
- `include/parking/`, `src/`: Money, Tariff, Session, PricingRule, FeeCalculator, Wallet, ExitGate
- `apps/`: demo, evidence and overflow programs
- `tests/`: framework-free C++ tests

## Design decisions
- The peak, round-up and surcharge expressions live in `Expressions.hpp`.
- Money is `long long` paise; no floating point in any fee or balance path.
- Rates and limits are written once, in `Tariff.hpp`.
- Peak windows are half-open, so 11:00 and 21:00 entries are off-peak.
- The wallet changes only if Rs 100 remains after the fee.
- New pricing behaviour is added as a `PricingRule` subclass.

## Assumptions (confirm with faculty)
- EV discount 20%, weekend discount 10% (by entry day), half paisa rounds up.
- Rule order: surcharge, EV, weekend, permit.
- A permit makes the fee zero; the Rs 100 minimum still applies at exit.

## Limitations
No persistence, no concurrent exits on one wallet, no permit expiry or pricing.

`apps/expressions.cpp` contains deliberately wrong expressions, so its warnings are expected.

`apps/must_not_compile.cpp` is compiled by hand with `-DTRY_1` to `-DTRY_5`; each must fail.

`config/rates.cfg` holds the hourly rates; `FeeCalculator::original(config::loadRateCard(file))` uses it.
Note: GCC 13 ThreadSanitizer did not report the unlocked wallet race here, although the balance was wrong.
