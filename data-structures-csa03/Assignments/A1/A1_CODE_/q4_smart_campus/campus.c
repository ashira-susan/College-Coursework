/* Tasks 2 and 3: four linear structures, a graph and a tree. */
#include <stdio.h>
#include <stdlib.h>

#define B 8
#define MAXD 16

typedef struct Node { char name[32]; struct Node *next; } Node;

int main(int argc, char **argv)
{
    FILE *f = fopen(argc > 1 ? argv[1] : "campus.txt", "r");
    char arr[B][32], dept[MAXD][32], stack[B][32], queue[B][32];
    int adj[B][B] = {{0}}, parent[MAXD];
    int n, m, k, i, j, a, b, top = 0, front = 0, rear = 0;
    Node *head = NULL, **tail = &head, *p;

    if (!f || fscanf(f, "%d", &n) != 1 || n != B) return 1;
    for (i = 0; i < B; i++)
        if (fscanf(f, "%31s", arr[i]) != 1) return 1;
    for (i = 0; i < B; i++) {
        p = malloc(sizeof *p);
        if (!p) return 1;
        snprintf(p->name, sizeof p->name, "%s", arr[i]);
        p->next = NULL;
        *tail = p;
        tail = &p->next;
        snprintf(stack[top++], 32, "%s", arr[i]);      /* push */
        snprintf(queue[rear++], 32, "%s", arr[i]);     /* enqueue */
    }
    printf("Array       :");
    for (i = 0; i < B; i++) printf(" %s", arr[i]);
    printf("\nLinked list :");
    for (p = head; p; p = p->next) printf(" %s", p->name);
    printf("\nStack (LIFO):");
    while (top > 0) printf(" %s", stack[--top]);
    printf("\nQueue (FIFO):");
    while (front < rear) printf(" %s", queue[front++]);
    printf("\n");

    if (fscanf(f, "%d", &m) != 1) return 1;
    for (i = 0; i < m; i++) {
        if (fscanf(f, "%d %d", &a, &b) != 2 || a < 0 || a >= B
            || b < 0 || b >= B) return 1;
        adj[a][b] = adj[b][a] = 1;
    }
    printf("\nAdjacency matrix\n");
    for (i = 0; i < B; i++) {
        for (j = 0; j < B; j++) printf("%d ", adj[i][j]);
        printf("  %d=%s\n", i, arr[i]);
    }
    printf("Neighbours of %s:", arr[2]);
    for (j = 0; j < B; j++)
        if (adj[2][j]) printf(" %s", arr[j]);
    printf("\n\nDepartment parent array\n");

    if (fscanf(f, "%d", &k) != 1 || k > MAXD) return 1;
    for (i = 0; i < k; i++) {
        if (fscanf(f, "%31s %d", dept[i], &parent[i]) != 2) return 1;
        printf("index %d  %-12s parent %2d\n", i, dept[i], parent[i]);
    }
    printf("Children of %s:", dept[1]);
    for (i = 0; i < k; i++)
        if (parent[i] == 1) printf(" %s", dept[i]);
    printf("\n");

    fclose(f);
    while (head) { p = head->next; free(head); head = p; }
    return 0;
}
