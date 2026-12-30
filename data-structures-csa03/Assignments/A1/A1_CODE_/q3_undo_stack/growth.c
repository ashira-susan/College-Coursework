/* Task 11: 100,000 pushes; build once per growth policy. */
#include "stack.h"
#include "stack_stats.h"
#include "../common_timer.h"
#ifndef GROW_FIXED
#define GROW_FIXED 0
#endif
#include <stdio.h>

int main(void)
{
    double total = 0;
    int run, i;
    for (run = 0; run < 10; run++) {
        Stack *s;
        clock_t a, b;
        st_reallocs = st_copied = st_moved = 0;
        s = st_create();
        if (!s) return 1;
        a = clock();
        for (i = 0; i < 100000; i++) st_push(s, i);
        b = clock();
        total += cpu_ms(a, b);
        st_destroy(s);
    }
    printf("%s %zu %zu %zu %.3f\n", GROW_FIXED ? "plus_10" : "doubling",
           st_reallocs, st_copied, st_moved, total / 10);
    return 0;
}
