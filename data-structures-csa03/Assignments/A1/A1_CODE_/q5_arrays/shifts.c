/* Task 10: measured shifts for insertion compared with n - k. */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const int sizes[] = {1000, 10000};
    const char *name[] = {"index0", "middle", "end"};
    int s, w;
    printf("%-6s %-7s %6s %9s %8s\n", "N", "WHERE", "K", "MEASURED",
           "FORMULA");
    for (s = 0; s < 2; s++)
        for (w = 0; w < 3; w++) {
            int n = sizes[s], k = w == 0 ? 0 : w == 1 ? n / 2 : n, i;
            int *a = calloc((size_t)n + 1, sizeof *a);
            long shifts = 0;
            if (!a) return 1;
            for (i = n; i > k; i--) { a[i] = a[i - 1]; shifts++; }
            a[k] = 1;
            printf("%-6d %-7s %6d %9ld %8d\n", n, name[w], k, shifts, n - k);
            free(a);
        }
    return 0;
}
