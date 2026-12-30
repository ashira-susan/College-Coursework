/* Q1 Tasks 9 and 11. */
#include "mess.h"
#include "../common_timer.h"
#include <stdlib.h>

#define RUNS 10
static volatile double sink;

static void task9(void)
{
    const int sizes[] = {10, 1000, 10000};
    int s;
    printf("TASK9\nFILE_RECORDS READ REJECTED AOS_BYTES PARALLEL_BYTES\n");
    for (s = 0; s < 3; s++) {
        char path[32];
        MealRecord *r;
        size_t rej, n, soa;
        snprintf(path, sizeof path, "mess_%d.txt", sizes[s]);
        n = load_records(path, &r, &rej, 0);
        soa = n * (sizeof(int) + 30 + sizeof(char) + sizeof(int)
                   + sizeof(double));
        printf("%d %zu %zu %zu %zu\n", sizes[s], n, rej, n * sizeof *r, soa);
        free(r);
    }
}

static void task11(void)
{
    const size_t sizes[] = {1000, 10000, 100000};
    static Bill table[TABLE_SIZE];
    int s;
    printf("TASK11\nRECORDS REPS_PER_RUN AOS_us PARALLEL_us RATIO\n");
    srand(11);
    for (s = 0; s < 3; s++) {
        size_t n = sizes[s], i;
        int reps = (int)(20000000 / n), run, k;
        MealRecord *r = calloc(n, sizeof *r);
        Parallel p;
        double aos = 0, soa = 0;
        if (!r) return;
        for (i = 0; i < n; i++) {
            r[i].id = 1000 + rand() % 200;
            r[i].meal = 'L';
            r[i].qty = 1 + rand() % 3;
            r[i].rate = 40 + rand() % 30;
        }
        if (!to_parallel(r, n, &p)) return;
        for (run = 0; run < RUNS; run++) {
            clock_t a = clock(), b;
            for (k = 0; k < reps; k++) {
                bills_aos(r, n, table);
                sink += table[1000 % TABLE_SIZE].total;
            }
            b = clock();
            aos += cpu_ms(a, b) * 1000.0 / reps;
            a = clock();
            for (k = 0; k < reps; k++) {
                bills_soa(&p, table);
                sink += table[1000 % TABLE_SIZE].total;
            }
            b = clock();
            soa += cpu_ms(a, b) * 1000.0 / reps;
        }
        printf("%zu %d %.2f %.2f %.2f\n", n, reps, aos / RUNS, soa / RUNS,
               aos / soa);
        free_parallel(&p);
        free(r);
    }
}

int main(void)
{
    task9();
    task11();
    return 0;
}
