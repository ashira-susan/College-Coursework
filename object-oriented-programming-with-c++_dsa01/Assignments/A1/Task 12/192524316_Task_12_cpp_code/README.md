# Smart-Parking Wallet: Task 12, Re-evaluate and Adapt

Requires g++ with C++17 support.

    make         # build
    make demo    # worked examples on the original design
    make test    # validate the revised design
    make clean

- `include/original.hpp`: baseline switch and Wallet
- `include/`, `src/fee.cpp`, `src/permit.cpp`: revised design
- `tests/test_design.cpp`: price matrix, regression, permit, boundaries
