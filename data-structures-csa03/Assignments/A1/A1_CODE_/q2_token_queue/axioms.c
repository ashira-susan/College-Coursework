/* Q2 Task 5: checks four queue axioms against the implementation. */
#include "queue.h"
#include <stdio.h>

static void report(const char *axiom, int ok)
{
    printf("%-48s %s\n", axiom, ok ? "PASS" : "FAIL");
}

int main(void)
{
    Queue *q = q_create(CAPACITY), *r = q_create(CAPACITY);
    int a = 0, b = 0;
    if (!q || !r) return 1;
    report("A1 IsEmpty(Create()) = true", q_is_empty(q));
    q_enqueue(q, 7);
    report("A2 IsEmpty(Enqueue(q,x)) = false", !q_is_empty(q));
    q_front(q, &a);
    report("A3 Front(Enqueue(Create(),x)) = x", a == 7);
    q_enqueue(q, 8);
    q_front(q, &b);
    report("A4 Front(Enqueue(q,x)) = Front(q), q non-empty", b == 7);
    q_destroy(q);
    q_destroy(r);
    return 0;
}
