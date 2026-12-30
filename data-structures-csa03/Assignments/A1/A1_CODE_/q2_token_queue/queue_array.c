/* Circular array implementation. */
#include "queue.h"
#include <stdlib.h>

struct Queue {
    int   *data;
    size_t front, count, cap;
};

Queue *q_create(size_t cap)
{
    Queue *q;
    if (cap == 0) return NULL;
    q = malloc(sizeof *q);
    if (!q) return NULL;
    q->data = malloc(cap * sizeof *q->data);
    if (!q->data) { free(q); return NULL; }
    q->front = q->count = 0;
    q->cap = cap;
    return q;
}

void q_destroy(Queue *q)
{
    if (q) { free(q->data); free(q); }
}

QStatus q_enqueue(Queue *q, int token)
{
    if (q->count == q->cap) return Q_FULL;
    q->data[(q->front + q->count) % q->cap] = token;
    q->count++;
    return Q_OK;
}

QStatus q_dequeue(Queue *q, int *token)
{
    if (q->count == 0) return Q_EMPTY;
    *token = q->data[q->front];
    q->front = (q->front + 1) % q->cap;
    q->count--;
    return Q_OK;
}

QStatus q_front(const Queue *q, int *token)
{
    if (q->count == 0) return Q_EMPTY;
    *token = q->data[q->front];
    return Q_OK;
}

int    q_is_empty(const Queue *q) { return q->count == 0; }
int    q_is_full(const Queue *q)  { return q->count == q->cap; }
size_t q_size(const Queue *q)     { return q->count; }
int    q_front_index(const Queue *q) { return (int)q->front; }

int q_rear_index(const Queue *q)
{
    return q->count ? (int)((q->front + q->count - 1) % q->cap) : -1;
}

size_t q_bytes(const Queue *q)
{
    return sizeof *q + q->cap * sizeof *q->data;
}
