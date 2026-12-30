/* Task 11: array vs linked-list traversal, 10 runs each. */
#include "../common_timer.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int v; struct Node *next; } Node;
static volatile long sink;

static double time_list(Node *head)
{
    double total = 0;
    int run;
    for (run = 0; run < 10; run++) {
        clock_t a = clock();
        long sum = 0;
        Node *p;
        for (p = head; p; p = p->next) sum += p->v;
        sink += sum;
        total += cpu_ms(a, clock());
    }
    return total / 10;
}

int main(void)
{
    const size_t sizes[] = {100000, 1000000};
    int s, run;
    printf("%-8s %9s %14s %18s\n", "N", "ARRAY_ms", "LIST_IN_ORDER_ms",
           "LIST_SHUFFLED_ms");
    srand(4);
    for (s = 0; s < 2; s++) {
        size_t n = sizes[s], i;
        int *a = malloc(n * sizeof *a);
        Node **node = malloc(n * sizeof *node);
        double ta = 0, seq, shuf;
        if (!a || !node) return 1;
        for (i = 0; i < n; i++) {
            a[i] = (int)i;
            node[i] = malloc(sizeof **node);
            if (!node[i]) return 1;
            node[i]->v = (int)i;
        }
        for (run = 0; run < 10; run++) {
            clock_t c = clock();
            long sum = 0;
            for (i = 0; i < n; i++) sum += a[i];
            sink += sum;
            ta += cpu_ms(c, clock());
        }
        for (i = 0; i < n; i++)
            node[i]->next = i + 1 < n ? node[i + 1] : NULL;
        seq = time_list(node[0]);
        for (i = n - 1; i > 0; i--) {          /* Fisher-Yates */
            size_t j = (size_t)rand() % (i + 1);
            Node *t = node[i]; node[i] = node[j]; node[j] = t;
        }
        for (i = 0; i < n; i++)
            node[i]->next = i + 1 < n ? node[i + 1] : NULL;
        shuf = time_list(node[0]);
        printf("%-8zu %9.3f %14.3f %18.3f\n", n, ta / 10, seq, shuf);
        for (i = 0; i < n; i++) free(node[i]);
        free(node);
        free(a);
    }
    return 0;
}
