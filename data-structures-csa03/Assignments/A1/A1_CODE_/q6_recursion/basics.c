/* Tasks 1, 4 and 12: recursive routines with call counters and tests. */
#include <stdio.h>

static long calls;

/* returns 0 on success, -1 if the result cannot be represented */
static int fact(int n, unsigned long long *out)
{
    unsigned long long r;
    calls++;
    if (n < 0 || n > 20) return -1;
    if (n <= 1) { *out = 1; return 0; }
    if (fact(n - 1, &r)) return -1;
    *out = (unsigned long long)n * r;
    return 0;
}

static unsigned long long fact_tail(int n, unsigned long long acc)
{
    calls++;
    return n <= 1 ? acc : fact_tail(n - 1, acc * (unsigned long long)n);
}

static unsigned long long fact_loop(int n)
{
    unsigned long long acc = 1;
    while (n > 1) acc *= (unsigned long long)n--;
    return acc;
}

static int gcd(int a, int b) { calls++; return b == 0 ? a : gcd(b, a % b); }

static double power_pos(double x, unsigned n)
{
    double h;
    calls++;
    if (n == 0) return 1.0;
    h = power_pos(x, n / 2);
    return (n % 2) ? h * h * x : h * h;
}

static double power(double x, int n)
{
    return n < 0 ? 1.0 / power_pos(x, (unsigned)-(long)n)
                 : power_pos(x, (unsigned)n);
}

static int bsearch_rec(const int *a, int lo, int hi, int key)
{
    int mid;
    calls++;
    if (lo > hi) return -1;
    mid = lo + (hi - lo) / 2;
    if (a[mid] == key) return mid;
    return a[mid] < key ? bsearch_rec(a, mid + 1, hi, key)
                        : bsearch_rec(a, lo, mid - 1, key);
}

static void t_fact(int n)
{
    unsigned long long v;
    calls = 0;
    if (fact(n, &v)) printf("fact(%d) = OVERFLOW (refused) calls=%ld\n", n, calls);
    else printf("fact(%d) = %llu  calls=%ld\n", n, v, calls);
}

int main(void)
{
    const int a[] = {3, 9, 14, 27, 31, 44, 58, 72};
    int r;
    double p;

    t_fact(0); t_fact(1); t_fact(4); t_fact(20); t_fact(21);
    calls = 0;
    {
        unsigned long long v = fact_tail(20, 1);
        printf("fact_tail(20) = %llu  calls=%ld\n", v, calls);
    }
    printf("fact_loop(20) = %llu\n", fact_loop(20));
    calls = 0; r = gcd(0, 0);   printf("gcd(0,0) = %d  calls=%ld\n", r, calls);
    calls = 0; r = gcd(0, 5);   printf("gcd(0,5) = %d  calls=%ld\n", r, calls);
    calls = 0; r = gcd(48, 18); printf("gcd(48,18) = %d  calls=%ld\n", r, calls);
    calls = 0; p = power(2, 0);  printf("power(2,0) = %g  calls=%ld\n", p, calls);
    calls = 0; p = power(2, 10); printf("power(2,10) = %g  calls=%ld\n", p, calls);
    calls = 0; p = power(2, -3); printf("power(2,-3) = %g  calls=%ld\n", p, calls);
    calls = 0; r = bsearch_rec(a, 0, 7, 44);
    printf("search 44 -> index %d  calls=%ld\n", r, calls);
    calls = 0; r = bsearch_rec(a, 0, 7, 50);
    printf("search 50 (absent) -> %d  calls=%ld\n", r, calls);
    calls = 0; r = bsearch_rec(a, 0, -1, 5);
    printf("search in empty array -> %d  calls=%ld\n", r, calls);
    return 0;
}
