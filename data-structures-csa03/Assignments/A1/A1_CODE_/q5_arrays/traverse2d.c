/* Task 11: row-order vs column-order traversal of 4096 x 4096. */
#include "../common_timer.h"
#include <stdio.h>
#include <stdlib.h>

#define N 4096
static volatile long sink;

int main(void)
{
    int *a = malloc((size_t)N * N * sizeof *a);
    double row = 0, col = 0;
    int run, i, j;
    if (!a) return 1;
    for (i = 0; i < N * N; i++) a[i] = i & 7;
    printf("%-4s %10s %10s\n", "RUN", "ROW_ms", "COLUMN_ms");
    for (run = 1; run <= 5; run++) {
        clock_t s = clock();
        long sum = 0;
        double r, c;
        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++) sum += a[(size_t)i * N + j];
        r = cpu_ms(s, clock());
        sink += sum;
        s = clock();
        sum = 0;
        for (j = 0; j < N; j++)
            for (i = 0; i < N; i++) sum += a[(size_t)i * N + j];
        c = cpu_ms(s, clock());
        sink += sum;
        printf("%-4d %10.2f %10.2f\n", run, r, c);
        row += r; col += c;
    }
    printf("%-4s %10.2f %10.2f\n", "MEAN", row / 5, col / 5);
    free(a);
    return 0;
}
