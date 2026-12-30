/* Linked-list implementation with the same interface. */
#include "queue.h"
#include <stdlib.h>

typedef struct Node { int token; struct Node *next; } Node;

struct Queue {
    Node  *head, *tail;
    size_t count, cap, removed;   /* removed gives the logical front index */
};

Queue *q_create(size_t cap)
{
    Queue *q;
    if (cap == 0) return NULL;
    q = calloc(1, sizeof *q);
    if (q) q->cap = cap;
    return q;
}

void q_destroy(Queue *q)
{
    if (!q) return;
    while (q->head) {
        Node *n = q->head;
        q->head = n->next;
        free(n);
    }
    free(q);
}

QStatus q_enqueue(Queue *q, int token)
{
    Node *n;
    if (q->count == q->cap) return Q_FULL;
    n = malloc(sizeof *n);
    if (!n) return Q_NOMEM;
    n->token = token;
    n->next = NULL;
    if (q->tail) q->tail->next = n; else q->head = n;
    q->tail = n;
    q->count++;
    return Q_OK;
}

QStatus q_dequeue(Queue *q, int *token)
{
    Node *n = q->head;
    if (!n) return Q_EMPTY;
    *token = n->token;
    q->head = n->next;
    if (!q->head) q->tail = NULL;
    free(n);
    q->count--;
    q->removed++;
    return Q_OK;
}

QStatus q_front(const Queue *q, int *token)
{
    if (!q->head) return Q_EMPTY;
    *token = q->head->token;
    return Q_OK;
}

int    q_is_empty(const Queue *q) { return q->count == 0; }
int    q_is_full(const Queue *q)  { return q->count == q->cap; }
size_t q_size(const Queue *q)     { return q->count; }
int    q_front_index(const Queue *q) { return (int)(q->removed % q->cap); }

int q_rear_index(const Queue *q)
{
    return q->count ? (int)((q->removed + q->count - 1) % q->cap) : -1;
}

size_t q_bytes(const Queue *q)
{
    return sizeof *q + q->count * sizeof(Node);
}
