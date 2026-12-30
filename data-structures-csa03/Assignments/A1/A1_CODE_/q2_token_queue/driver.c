/* Reads an operation script and uses only the queue.h interface. */
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "ops.txt";
    size_t cap = argc > 2 ? strtoul(argv[2], NULL, 10) : CAPACITY;
    FILE *f = fopen(path, "r");
    Queue *q = q_create(cap);
    char cmd[16];
    int x;

    if (!f || !q) { fprintf(stderr, "cannot start\n"); return 1; }
    printf("%-10s %-10s %5s %4s %4s\n", "OP", "RESULT", "FRONT", "REAR",
           "SIZE");
    while (fscanf(f, "%15s", cmd) == 1) {
        char op[32], res[32];
        snprintf(op, sizeof op, "%s", cmd);
        if (strcmp(cmd, "ENQ") == 0 && fscanf(f, "%d", &x) == 1) {
            snprintf(op, sizeof op, "ENQ_%d", x);
            snprintf(res, sizeof res, "%s",
                     q_enqueue(q, x) == Q_OK ? "ok" : "FULL");
        } else if (strcmp(cmd, "DEQ") == 0) {
            if (q_dequeue(q, &x) == Q_OK) snprintf(res, sizeof res, "%d", x);
            else snprintf(res, sizeof res, "EMPTY");
        } else if (strcmp(cmd, "FRONT") == 0) {
            if (q_front(q, &x) == Q_OK) snprintf(res, sizeof res, "%d", x);
            else snprintf(res, sizeof res, "EMPTY");
        } else if (strcmp(cmd, "SIZE") == 0) {
            snprintf(res, sizeof res, "%zu", q_size(q));
        } else {
            snprintf(res, sizeof res, "BAD_COMMAND");
        }
        printf("%-10s %-10s %5d %4d %4zu\n", op, res, q_front_index(q),
               q_rear_index(q), q_size(q));
    }
    fclose(f);
    q_destroy(q);
    return 0;
}
