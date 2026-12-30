/* Task 11: ./depth plain|tail n */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long sum_plain(long long n)
{
    if (n == 0) return 0;
    return n + sum_plain(n - 1);
}

long long sum_tail(long long n, long long acc)
{
    if (n == 0) return acc;
    return sum_tail(n - 1, acc + n);
}

int main(int argc, char **argv)
{
    long long n, r;
    if (argc != 3) return 2;
    n = atoll(argv[2]);
    r = strcmp(argv[1], "tail") == 0 ? sum_tail(n, 0) : sum_plain(n);
    printf("%lld\n", r);
    return 0;
}
