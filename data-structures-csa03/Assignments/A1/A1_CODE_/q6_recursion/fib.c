/* Tasks 2 and 9: three Fibonacci versions. */
#include "../common_timer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long long count, memo[100];

static long long fib_rec(int n)
{
    count++;
    return n < 2 ? n : fib_rec(n - 1) + fib_rec(n - 2);
}

static long long fib_memo(int n)
{
    count++;
    if (n < 2) return n;
    if (memo[n]) return memo[n];
    return memo[n] = fib_memo(n - 1) + fib_memo(n - 2);
}

static long long fib_iter(int n)
{
    long long a = 0, b = 1;
    int i;
    for (i = 0; i < n; i++) {
        long long t = a + b;
        a = b; b = t;
        count++;
    }
    return a;
}

static double time_us(long long (*f)(int), int n, long long *value)
{
    volatile int vn = n;
    volatile long long sink;
    long reps = 0;
    clock_t a = clock(), b;
    do {
        memset(memo, 0, sizeof memo);
        count = 0;
        sink = f(vn);
        reps++;
        b = clock();
    } while (cpu_ms(a, b) < 100.0);
    *value = sink;
    return cpu_ms(a, b) * 1000.0 / (double)reps;
}

/* values of n: command line if given, otherwise tests.txt */
int main(int argc, char **argv)
{
    int ns[16], count_n = 0, v_in;
    long long (*f[])(int) = {fib_rec, fib_memo, fib_iter};
    const char *name[] = {"plain", "memo", "iterative"};
    int i, k;
    if (argc > 1) {
        for (i = 1; i < argc && count_n < 16; i++)
            if (sscanf(argv[i], "%d", &v_in) == 1) ns[count_n++] = v_in;
    } else {
        FILE *in = fopen("tests.txt", "r");
        if (!in) { perror("tests.txt"); return 1; }
        while (count_n < 16 && fscanf(in, "%d", &v_in) == 1)
            ns[count_n++] = v_in;
        fclose(in);
    }
    for (i = 0; i < count_n; i++)
        if (ns[i] < 0 || ns[i] > 45) {
            fprintf(stderr, "n must be between 0 and 45\n");
            return 1;
        }
    printf("%-3s %-10s %9s %10s %14s\n", "N", "VERSION", "FIB", "CALLS",
           "TIME_us");
    for (i = 0; i < count_n; i++)
        for (k = 0; k < 3; k++) {
            long long v;
            double t = time_us(f[k], ns[i], &v);
            printf("%-3d %-10s %9lld %10lld %14.4f\n", ns[i], name[k], v,
                   count, t);
        }
    return 0;
}
