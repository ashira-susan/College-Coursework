/* Task 4: triplet storage, transpose and expansion. */
#include <stdio.h>
#include <stdlib.h>
#include "sparse.h"

static void show(const char *title, const Sparse *s)
{
    int i;
    printf("%s (%d x %d, t=%d)\n  row col val\n", title, s->rows, s->cols,
           s->t);
    for (i = 0; i < s->t; i++)
        printf("  %3d %3d %3d\n", s->e[i].row, s->e[i].col, s->e[i].val);
}

static void expand(const Sparse *s)
{
    int *m = calloc((size_t)s->rows * (size_t)s->cols, sizeof *m), i, j;
    if (!m) return;
    for (i = 0; i < s->t; i++)
        m[s->e[i].row * s->cols + s->e[i].col] = s->e[i].val;
    printf("Full matrix rebuilt from triplets\n");
    for (i = 0; i < s->rows; i++) {
        for (j = 0; j < s->cols; j++) printf("%3d", m[i * s->cols + j]);
        printf("\n");
    }
    free(m);
}

int main(int argc, char **argv)
{
    FILE *f = fopen(argc > 1 ? argv[1] : "grid.txt", "r");
    Sparse a = {0, 0, 0, NULL}, b;
    Triple x;
    int cap = 0;
    if (!f || fscanf(f, "%d %d", &a.rows, &a.cols) != 2) return 1;
    while (fscanf(f, "%d %d %d", &x.row, &x.col, &x.val) == 3) {
        if (x.row < 0 || x.row >= a.rows || x.col < 0 || x.col >= a.cols) {
            fprintf(stderr, "triplet out of range\n");
            return 1;
        }
        if (a.t == cap) {
            Triple *p;
            cap = cap ? 2 * cap : 8;
            p = realloc(a.e, (size_t)cap * sizeof *p);
            if (!p) return 1;
            a.e = p;
        }
        a.e[a.t++] = x;
    }
    fclose(f);
    show("Triplet form", &a);
    expand(&a);
    if (!sp_transpose(&a, &b)) return 1;
    show("Transpose", &b);
    free(a.e);
    free(b.e);
    return 0;
}
