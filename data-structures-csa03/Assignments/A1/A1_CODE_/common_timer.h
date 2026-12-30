/* Shared timing helper used by the benchmark programs. */
#ifndef COMMON_TIMER_H
#define COMMON_TIMER_H
#include <time.h>
static inline double cpu_ms(clock_t a, clock_t b)
{
    return 1000.0 * (double)(b - a) / CLOCKS_PER_SEC;
}
#endif
