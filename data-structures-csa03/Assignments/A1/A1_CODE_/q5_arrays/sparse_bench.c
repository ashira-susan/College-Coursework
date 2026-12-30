/* Task 12: bytes and transpose time, full matrix vs triplets. */
#include "../common_timer.h"
#include <stdio.h>
#include <stdlib.h>
#include "sparse.h"

#define N 100
#define REPS 5000
static volatile long sink;

int main(void)
{
    const int pct[] = {1, 5, 10, 30, 40};
    static int full[N][N], tr[N][N];
    int p, i, j, k, run;
    printf("%-4s %6s %10s %13s %9s %12s %8s\n", "PCT", "T", "FULL_BYTES",
           "TRIPLET_BYTES", "FULL_us", "TRIPLET_us", "SMALLER");
    srand(12);
    for (p = 0; p < 5; p++) {
        Sparse a = {N, N, 0, NULL}, b;
        int want = N * N * pct[p] / 100;
        double tf = 0, ts = 0;
        size_t fb = sizeof full, sb;
        for (i = 0; i < N; i++)
            for (j = 0; j < N; j++) full[i][j] = 0;
        while (a.t < want) {
            i = rand() % N; j = rand() % N;
            if (!full[i][j]) { full[i][j] = 1 + rand() % 9; a.t++; }
        }
        a.e = malloc((size_t)want * sizeof *a.e);
        if (!a.e) return 1;
        for (i = 0, k = 0; i < N; i++)
            for (j = 0; j < N; j++)
                if (full[i][j]) {
                    a.e[k].row = i; a.e[k].col = j;
                    a.e[k++].val = full[i][j];
                }
        sb = 3 * sizeof(int) + (size_t)a.t * sizeof(Triple);
        for (run = 0; run < 5; run++) {
            clock_t s = clock();
            for (k = 0; k < REPS; k++) {
                for (i = 0; i < N; i++)
                    for (j = 0; j < N; j++) tr[j][i] = full[i][j];
                sink += tr[k % N][(k * 7) % N];
            }
            tf += cpu_ms(s, clock()) * 1000.0 / REPS;
            s = clock();
            for (k = 0; k < REPS; k++) {
                if (!sp_transpose(&a, &b)) return 1;
                sink += b.e[k % b.t].val;
                free(b.e);
            }
            ts += cpu_ms(s, clock()) * 1000.0 / REPS;
        }
        printf("%-4d %6d %10zu %13zu %9.2f %12.2f %8s\n", pct[p], a.t, fb, sb,
               tf / 5, ts / 5, sb < fb ? "triplet" : "full");
        free(a.e);
    }
    printf("break-even t = %zu\n",
           (sizeof full - 3 * sizeof(int)) / sizeof(Triple));
    return 0;
}
