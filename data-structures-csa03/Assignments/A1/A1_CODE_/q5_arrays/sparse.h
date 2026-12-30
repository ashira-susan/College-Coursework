#ifndef SPARSE_H
#define SPARSE_H
typedef struct { int row, col, val; } Triple;
typedef struct { int rows, cols, t; Triple *e; } Sparse;

/* Counting (fast) transpose, O(cols + t). Returns 0 on failure. */
static int sp_transpose(const Sparse *a, Sparse *b)
{
    int *start = calloc((size_t)a->cols + 1, sizeof *start), i;
    b->rows = a->cols; b->cols = a->rows; b->t = a->t;
    b->e = malloc((size_t)(a->t ? a->t : 1) * sizeof *b->e);
    if (!start || !b->e) { free(start); return 0; }
    for (i = 0; i < a->t; i++) start[a->e[i].col + 1]++;
    for (i = 1; i <= a->cols; i++) start[i] += start[i - 1];
    for (i = 0; i < a->t; i++) {
        Triple x = a->e[i];
        Triple *d = &b->e[start[x.col]++];
        d->row = x.col; d->col = x.row; d->val = x.val;
    }
    free(start);
    return 1;
}
#endif
