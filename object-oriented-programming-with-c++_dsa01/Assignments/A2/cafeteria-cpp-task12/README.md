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

## Task 3: return by reference
    ./priciest_ref && ./three_returns
`evidence/dangling_local.cpp` and `evidence/vector_dangling.cpp` are deliberately wrong; build them with
`-g -fsanitize=address` to see the reports. `evidence/copy_not_assignable.cpp` must not compile.

## Task 6: function overloading
    ./predict_overload && ./overload_rules && ./alternatives
`evidence/` also holds return_type_only, long_argument, top_level_const, value_vs_reference and
two_arguments, each of which must fail to compile. The unused-parameter warnings in
predict_overload come from the program as given.

## Task 8: arrays within a class
    ./array_demo && ./container_compare && ./array_tests
`include/cafeteria/array_order.hpp` is a prices-only order with a built-in array member.
`evidence/public_array.cpp` is deliberately wrong; build it with `-g -fsanitize=address,undefined`.

## Task 10: arrays of objects
    ./menu_array && ./lifetime_trace && ./copy_cost && ./pointer_array && ./total_timing
`evidence/no_default_ctor.cpp` and `evidence/range_for_pointer.cpp` must not compile.
`evidence/leak.cpp` leaks on purpose; build it with `-g -fsanitize=address`.

## Task 12: design change
    ./original_design && ./patched_design && ./revised_demo && ./design_tests
`original_design.cpp` and `patched_design.cpp` are deliberately inadequate baselines.
The revised design is the library plus `include/cafeteria/discount_rule.hpp`.
