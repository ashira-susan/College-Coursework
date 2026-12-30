/* Task 1: 1-D array operations that report shifts or swaps. */
#include <stdio.h>
#define MAX 64

static void show(const char *t, const int *a, int n, const char *what, int c)
{
    int i;
    printf("%-22s [", t);
    for (i = 0; i < n; i++) printf("%s%d", i ? " " : "", a[i]);
    printf("]");
    if (what) printf("  %s=%d", what, c);
    printf("\n");
}

static int insert_at(int *a, int *n, int pos, int v)
{
    int i, shifts = 0;
    if (*n >= MAX || pos < 0 || pos > *n) return -1;
    for (i = *n; i > pos; i--, shifts++) a[i] = a[i - 1];
    a[pos] = v;
    (*n)++;
    return shifts;
}

static int delete_at(int *a, int *n, int pos)
{
    int i, shifts = 0;
    if (pos < 0 || pos >= *n) return -1;
    for (i = pos; i < *n - 1; i++, shifts++) a[i] = a[i + 1];
    (*n)--;
    return shifts;
}

static int search(const int *a, int n, int key)
{
    int i;
    for (i = 0; i < n; i++)
        if (a[i] == key) return i;
    return -1;
}

static int reverse(int *a, int n)
{
    int i, swaps = 0;
    for (i = 0; i < n / 2; i++, swaps++) {
        int t = a[i]; a[i] = a[n - 1 - i]; a[n - 1 - i] = t;
    }
    return swaps;
}

int main(void)
{
    FILE *f = fopen("waiting.txt", "r");
    int a[MAX], n = 0, c;
    if (!f) return 1;
    while (n < MAX && fscanf(f, "%d", &a[n]) == 1) n++;
    fclose(f);
    show("waiting list", a, n, NULL, 0);
    c = insert_at(a, &n, 2, 99);
    show("insert 99 at index 2", a, n, "shifts", c);
    c = delete_at(a, &n, 4);
    show("delete at index 4", a, n, "shifts", c);
    printf("linear search 99 -> index %d\n", search(a, n, 99));
    printf("linear search 500 -> index %d\n", search(a, n, 500));
    c = reverse(a, n);
    show("reversed in place", a, n, "swaps", c);
    printf("insert at index 40 -> %d (rejected)\n", insert_at(a, &n, 40, 1));
    return 0;
}
