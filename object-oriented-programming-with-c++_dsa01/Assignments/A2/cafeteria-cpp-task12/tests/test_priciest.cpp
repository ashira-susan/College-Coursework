// Checks the reference returned by the Task 3 function.
#define main task3_demo_main
#include "../apps/priciest_ref.cpp"
#undef main

int main() {
    int passed = 0, failed = 0;
    auto check = [&](bool ok) { ok ? ++passed : ++failed; };

    int a[] = {4500, 12000, 8000, 6000};
    check(&priciest(a, 4) == &a[1]);          // the element, not a copy
    priciest(a, 4) -= 1000;
    check(a[0] == 4500 && a[1] == 11000 && a[2] == 8000 && a[3] == 6000);
    int first[] = {9, 1, 2};
    check(&priciest(first, 3) == &first[0]);
    int last[] = {1, 2, 9};
    check(&priciest(last, 3) == &last[2]);
    int tie[] = {7, 9, 9};
    check(&priciest(tie, 3) == &tie[1]);
    int one[] = {5};
    check(&priciest(one, 1) == &one[0]);
    int neg[] = {-5, -2, -9};
    check(&priciest(neg, 3) == &neg[1]);

    std::cout << passed << " checks passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
