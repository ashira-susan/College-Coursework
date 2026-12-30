/* Task 12: adjacency matrix vs adjacency list, V=100, E=300. */
#include <stdio.h>
#include <stdlib.h>

#define V 100
#define E 300

typedef struct Adj { int v; struct Adj *next; } Adj;
static size_t bytes;

static void *counted(size_t n)
{
    void *p = calloc(1, n);
    if (!p) exit(1);
    bytes += n;
    return p;
}

int main(void)
{
    int (*m)[V], edges = 0, nodes = 0, i;
    char (*mc)[V];
    Adj **head;
    size_t mat_int, mat_char, list;

    bytes = 0; m = counted(sizeof(int[V][V])); mat_int = bytes;
    bytes = 0; mc = counted(sizeof(char[V][V])); mat_char = bytes;
    bytes = 0; head = counted(V * sizeof *head);
    srand(100);
    while (edges < E) {
        int a = rand() % V, b = rand() % V, k;
        if (a == b || m[a][b]) continue;
        m[a][b] = m[b][a] = 1;
        mc[a][b] = mc[b][a] = 1;
        for (k = 0; k < 2; k++) {
            Adj *x = counted(sizeof *x);
            x->v = k ? a : b;
            x->next = head[k ? b : a];
            head[k ? b : a] = x;
            nodes++;
        }
        edges++;
    }
    list = bytes;
    printf("sizeof(int)=%zu char=%zu pointer=%zu node=%zu\n", sizeof(int),
           sizeof(char), sizeof(void *), sizeof(Adj));
    printf("edges=%d list_nodes=%d\n", edges, nodes);
    printf("matrix_int %zu\nmatrix_char %zu\nadj_list %zu\n", mat_int,
           mat_char, list);
    for (i = 0; i < V; i++)
        while (head[i]) { Adj *t = head[i]->next; free(head[i]); head[i] = t; }
    free(head); free(mc); free(m);
    return 0;
}
