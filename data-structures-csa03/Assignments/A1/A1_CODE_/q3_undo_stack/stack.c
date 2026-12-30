#include "stack.h"
#include "stack_stats.h"
#include <stdlib.h>

#ifndef GROW_FIXED
#define GROW_FIXED 0            /* 0 = doubling, 10 = grow by ten */
#endif

struct Stack {
    int   *data;
    size_t top;                 /* number of stored elements */
    size_t capacity;
};

size_t st_reallocs, st_copied, st_moved;

Stack *st_create(void)
{
    Stack *s = malloc(sizeof *s);
    if (!s) return NULL;
    s->data = malloc(4 * sizeof *s->data);
    if (!s->data) { free(s); return NULL; }
    s->top = 0;
    s->capacity = 4;
    return s;
}

void st_destroy(Stack *s)
{
    if (s) { free(s->data); free(s); }
}

static StStatus grow(Stack *s)
{
    size_t cap = GROW_FIXED ? s->capacity + GROW_FIXED : s->capacity * 2;
    int *old = s->data;
    size_t old_address = (size_t)old;
    int *t = realloc(old, cap * sizeof *t);
    if (!t) return ST_NOMEM;            /* old block is still valid */
    st_reallocs++;
    st_copied += s->top;                /* model: every element copied */
    if ((size_t)t != old_address) st_moved += s->top;
    s->data = t;
    s->capacity = cap;
    return ST_OK;
}

StStatus st_push(Stack *s, int value)
{
    if (!s) return ST_NULL;
    if (s->top == s->capacity && grow(s) != ST_OK) return ST_NOMEM;
    s->data[s->top++] = value;
    return ST_OK;
}

StStatus st_pop(Stack *s, int *out)
{
    if (!s || !out) return ST_NULL;
    if (s->top == 0) return ST_EMPTY;
    *out = s->data[--s->top];
    return ST_OK;
}

StStatus st_peek(const Stack *s, int *out)
{
    if (!s || !out) return ST_NULL;
    if (s->top == 0) return ST_EMPTY;
    *out = s->data[s->top - 1];
    return ST_OK;
}

size_t st_size(const Stack *s)   { return s ? s->top : 0; }
int    st_is_empty(const Stack *s) { return st_size(s) == 0; }
