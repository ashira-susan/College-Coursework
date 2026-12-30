/* Tasks 3 and 10: Tower of Hanoi. */
#include "../common_timer.h"
#include <stdio.h>

static unsigned long long moves;

static void hanoi(int n, char from, char to, char via, int print)
{
    if (n == 0) return;
    hanoi(n - 1, from, via, to, print);
    moves++;
    if (print) printf("  move disk %d: %c -> %c\n", n, from, to);
    hanoi(n - 1, via, to, from, print);
}

int main(void)
{
    int n;
    clock_t a;
    double total = 0;
    for (n = 1; n <= 4; n++) {
        printf("n = %d\n", n);
        moves = 0;
        hanoi(n, 'A', 'C', 'B', 1);
    }
    printf("TABLE\n%-3s %9s %9s %6s\n", "N", "MOVES", "2^n-1", "MATCH");
    for (n = 1; n <= 20; n++) {
        moves = 0;
        hanoi(n, 'A', 'C', 'B', 0);
        printf("%-3d %9llu %9llu %6s\n", n, moves, (1ULL << n) - 1,
               moves == (1ULL << n) - 1 ? "yes" : "NO");
    }
    for (n = 0; n < 5; n++) {
        volatile int vn = 25;
        moves = 0;
        a = clock();
        hanoi(vn, 'A', 'C', 'B', 0);
        total += cpu_ms(a, clock());
    }
    printf("n=25 moves=%llu mean_time_ms=%.2f (5 runs)\n", moves, total / 5);
    return 0;
}
