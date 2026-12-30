/* Tasks 3, 6 and 9: address calculation for any bounds. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static intptr_t loc_row(intptr_t base, int i, int j, int l1, int l2,
                        int u2, int w)
{
    intptr_t cols = u2 - l2 + 1;
    return base + ((intptr_t)(i - l1) * cols + (j - l2)) * w;
}

static intptr_t loc_col(intptr_t base, int i, int j, int l1, int u1,
                        int l2, int w)
{
    intptr_t rows = u1 - l1 + 1;
    return base + ((intptr_t)(j - l2) * rows + (i - l1)) * w;
}

int main(void)
{
    static int a[6][8];                     /* logical A[1..6][1..8] */
    intptr_t base = (intptr_t)&a[0][0];
    int k, bad = 0;

    printf("Task6 A[-5..10][3..20] base 1000 w 4, A[2][7]\n");
    printf("row-major    %ld\n", (long)loc_row(1000, 2, 7, -5, 3, 20, 4));
    printf("column-major %ld\n", (long)loc_col(1000, 2, 7, -5, 10, 3, 4));
    printf("Task6 A[0..3][0..4][0..5] base 500 w 2, A[2][3][4]\n");
    printf("row-major    %d\n", 500 + ((2 * 5 + 3) * 6 + 4) * 2);

    printf("TASK9\n%-3s %-3s %-9s %-9s %-6s\n", "I", "J", "FORMULA",
           "POINTER", "MATCH");
    srand(9);
    for (k = 0; k < 10; k++) {
        int i = 1 + rand() % 6, j = 1 + rand() % 8;
        long formula = (long)(loc_row(base, i, j, 1, 1, 8, sizeof(int)) - base);
        long actual = (long)((char *)&a[i-1][j-1] - (char *)&a[0][0]);
        printf("%-3d %-3d %-9ld %-9ld %-6s\n", i, j, formula, actual,
               formula == actual ? "yes" : "NO");
        if (formula != actual) bad++;
    }
    printf("mismatches=%d\n", bad);
    return bad;
}
