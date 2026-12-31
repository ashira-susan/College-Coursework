# Annapoorna Campus Cafeteria: Token and Billing System (C++17)

## Build and run
    make && make test
    ./cafeteria_demo
    ./load_test && ./define_before_use
CMake: `cmake -S . -B build && cmake --build build && ctest --test-dir build`

## Modules
- `types.hpp`: Item, Order, TokenRegister, enums and limits
- `cafeteria.hpp`: all function prototypes (default arguments only here)
- `order.cpp`, `billing.cpp`, `tokens.cpp`: definitions

## Compiler evidence (compile by hand with `g++ -std=c++17 -c evidence/<file>`)
Expected to fail: `missing_prototype`, `ambiguous`, `repeated_default`, `mutual_no_prototype`.
`g++ evidence/drift_def.cpp evidence/drift_use.cpp -o drift` links but is undefined behaviour.

## Assumptions
Student discount 10%, combo 15%, discount before GST, half a paisa rounds up.

## Limitations
No persistence, menu file or thread safety; combo eligibility is decided by the caller.
