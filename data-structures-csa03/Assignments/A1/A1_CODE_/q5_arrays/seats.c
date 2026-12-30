/* Task 2: seat matrix in one malloc-ed block. */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    FILE *f = fopen(argc > 1 ? argv[1] : "seats.txt", "r");
    int r, c, i, j, *s;
    if (!f || fscanf(f, "%d %d", &r, &c) != 2 || r <= 0 || c <= 0) return 1;
    s = malloc((size_t)r * (size_t)c * sizeof *s);
    if (!s) return 1;
    for (i = 0; i < r * c; i++)
        if (fscanf(f, "%d", &s[i]) != 1 || (s[i] != 0 && s[i] != 1)) {
            fprintf(stderr, "bad seat value\n");
            return 1;
        }
    fclose(f);
    printf("Seat matrix %d x %d (row total on the right)\n", r, c);
    for (i = 0; i < r; i++) {
        int sum = 0;
        for (j = 0; j < c; j++) { printf("%d ", s[i * c + j]); sum += s[i*c+j]; }
        printf("| %d\n", sum);
    }
    printf("Column totals:");
    for (j = 0; j < c; j++) {
        int sum = 0;
        for (i = 0; i < r; i++) sum += s[i * c + j];
        printf(" %d", sum);
    }
    printf("\nTranspose %d x %d\n", c, r);
    for (j = 0; j < c; j++) {
        for (i = 0; i < r; i++) printf("%d ", s[i * c + j]);
        printf("\n");
    }
    free(s);
    return 0;
}
