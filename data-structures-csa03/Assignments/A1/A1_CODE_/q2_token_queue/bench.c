/* Q2 Task 11: enqueue-dequeue pairs, 5 runs each. */
#include "queue.h"
#include "../common_timer.h"
#include <stdio.h>

static volatile long sink;

int main(void)
{
    const long pairs[] = {100000, 1000000};
    int s, run;
    printf("%-8s %9s %10s %10s\n", "IMPL", "PAIRS", "MEAN_ms", "ns_PER_PAIR");
    for (s = 0; s < 2; s++) {
        double total = 0;
        for (run = 0; run < 5; run++) {
            Queue *q = q_create(1024);
            long i;
            int x, k;
            clock_t a, b;
            if (!q) return 1;
            for (k = 0; k < 8; k++) q_enqueue(q, k);
            a = clock();
            for (i = 0; i < pairs[s]; i++) {
                q_enqueue(q, (int)i);
                if (q_dequeue(q, &x) == Q_OK) sink += x;
            }
            b = clock();
            total += cpu_ms(a, b);
            q_destroy(q);
        }
#ifdef USE_LIST
        printf("%-8s", "list");
#else
        printf("%-8s", "array");
#endif
        printf(" %9ld %10.3f %10.2f\n", pairs[s], total / 5,
               total / 5 * 1e6 / (double)pairs[s]);
    }
    return 0;
}
