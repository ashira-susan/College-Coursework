/* Linked-list storage behind the unchanged stack.h. */
#include "stack.h"
#include <stdlib.h>

typedef struct Node { int value; struct Node *next; } Node;
struct Stack { Node *head; size_t size; };

Stack *st_create(void) { return calloc(1, sizeof(Stack)); }

void st_destroy(Stack *s)
{
    if (!s) return;
    while (s->head) {
        Node *n = s->head;
        s->head = n->next;
        free(n);
    }
    free(s);
}

StStatus st_push(Stack *s, int value)
{
    Node *n;
    if (!s) return ST_NULL;
    n = malloc(sizeof *n);
    if (!n) return ST_NOMEM;
    n->value = value;
    n->next = s->head;
    s->head = n;
    s->size++;
    return ST_OK;
}

StStatus st_pop(Stack *s, int *out)
{
    Node *n;
    if (!s || !out) return ST_NULL;
    n = s->head;
    if (!n) return ST_EMPTY;
    *out = n->value;
    s->head = n->next;
    free(n);
    s->size--;
    return ST_OK;
}

StStatus st_peek(const Stack *s, int *out)
{
    if (!s || !out) return ST_NULL;
    if (!s->head) return ST_EMPTY;
    *out = s->head->value;
    return ST_OK;
}

size_t st_size(const Stack *s)     { return s ? s->size : 0; }
int    st_is_empty(const Stack *s) { return st_size(s) == 0; }
