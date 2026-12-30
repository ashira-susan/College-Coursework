/* Tasks 4 and 10: shifts for array insertion, hops for list insertion. */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int v; struct Node *next; } Node;

long array_insert(int *a, size_t *n, size_t pos, int v)
{
    size_t i;
    long shifts = 0;
    for (i = *n; i > pos; i--, shifts++) a[i] = a[i - 1];
    a[pos] = v;
    (*n)++;
    return shifts;
}

long list_insert(Node **head, Node **tail, size_t pos, int v)
{
    Node *x = malloc(sizeof *x), *p;
    long hops = 0;
    size_t i;
    if (!x) return -1;
    x->v = v;
    if (pos == 0) {
        x->next = *head;
        *head = x;
    } else {
        p = *head;
        for (i = 1; i < pos; i++, hops++) p = p->next;
        x->next = p->next;
        p->next = x;
    }
    if (!x->next) *tail = x;
    return hops;
}

int main(void)
{
    const size_t sizes[] = {1000, 10000};
    const char *where[] = {"front", "middle", "end"};
    int s, w;
    printf("%-6s %-7s %12s %10s\n", "N", "WHERE", "ARRAY_SHIFTS", "LIST_HOPS");
    for (s = 0; s < 2; s++) {
        for (w = 0; w < 3; w++) {
            size_t n = sizes[s], i, len = n;
            size_t pos = w == 0 ? 0 : w == 1 ? n / 2 : n;
            int *a = calloc(n + 1, sizeof *a);
            Node *head = NULL, *tail = NULL, *p;
            long sh, ho;
            if (!a) return 1;
            for (i = 0; i < n; i++) list_insert(&head, &tail, 0, (int)i);
            sh = array_insert(a, &len, pos, -1);
            ho = list_insert(&head, &tail, pos, -1);
            printf("%-6zu %-7s %12ld %10ld\n", n, where[w], sh, ho);
            while (head) { p = head->next; free(head); head = p; }
            free(a);
        }
    }
    return 0;
}
