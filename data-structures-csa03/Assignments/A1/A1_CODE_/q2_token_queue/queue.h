#ifndef QUEUE_H
#define QUEUE_H
#include <stddef.h>

#ifndef CAPACITY
#define CAPACITY 5
#endif

typedef struct Queue Queue;
typedef enum { Q_OK, Q_FULL, Q_EMPTY, Q_NOMEM } QStatus;

Queue  *q_create(size_t capacity);
void    q_destroy(Queue *q);
QStatus q_enqueue(Queue *q, int token);
QStatus q_dequeue(Queue *q, int *token);
QStatus q_front(const Queue *q, int *token);
int     q_is_empty(const Queue *q);
int     q_is_full(const Queue *q);
size_t  q_size(const Queue *q);
int     q_front_index(const Queue *q);
int     q_rear_index(const Queue *q);   /* -1 when empty */
size_t  q_bytes(const Queue *q);        /* bytes requested from the heap */
#endif
