/* Q2 Task 12: bytes needed for 1,000 waiting tokens. */
#include "queue.h"
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    struct mallinfo2 before, after;
    Queue *q;
    int i;
    printf("%s", "");           /* allocate the stdio buffer first */
    fflush(stdout);
    {   /* warm up the allocator so its own bookkeeping is not counted */
        void *volatile warm = malloc(200);
        free(warm);
    }
    before = mallinfo2();
    q = q_create(1000);
    if (!q) return 1;
    for (i = 0; i < 1000; i++) q_enqueue(q, i);
    after = mallinfo2();
#ifdef USE_LIST
    printf("list ");
#else
    printf("array ");
#endif
    printf("%zu %zu\n", q_bytes(q), after.uordblks - before.uordblks);
    q_destroy(q);
    return 0;
}
