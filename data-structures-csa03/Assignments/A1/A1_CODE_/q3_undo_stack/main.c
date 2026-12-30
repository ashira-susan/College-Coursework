/* Replays edits.txt using only stack.h. */
#include "stack.h"
#include <stdio.h>

int main(int argc, char **argv)
{
    FILE *f = fopen(argc > 1 ? argv[1] : "edits.txt", "r");
    Stack *s = st_create();
    char line[64];
    long actions = 0, pushes = 0, pops = 0, requested = 0;
    int code, n, v;

    if (!f || !s) { fprintf(stderr, "cannot start\n"); return 1; }
    printf("%-8s %8s %8s\n", "ACTIONS", "SIZE", "TOP");
    while (fgets(line, sizeof line, f)) {
        if (sscanf(line, "U %d", &n) == 1) {
            requested += n;
            while (n-- > 0 && st_pop(s, &v) == ST_OK) pops++;
        } else if (sscanf(line, "%d", &code) == 1) {
            if (st_push(s, code) != ST_OK) break;
            pushes++;
            if (++actions % 1000 == 0) {
                if (st_peek(s, &v) == ST_OK)
                    printf("%-8ld %8zu %8d\n", actions, st_size(s), v);
                else
                    printf("%-8ld %8zu %8s\n", actions, st_size(s), "-");
            }
        }
    }
    printf("Pushes=%ld  Undo_requested=%ld  Successful_pops=%ld\n",
           pushes, requested, pops);
    printf("Final_size=%zu  Pushes-Pops=%ld  Check=%s\n", st_size(s),
           pushes - pops,
           (long)st_size(s) == pushes - pops ? "OK" : "MISMATCH");
    fclose(f);
#ifndef SKIP_DESTROY
    st_destroy(s);
#endif
    return 0;
}
