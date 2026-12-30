/* Q1 Tasks 1-4: ./mess [file] [--layout] */
#include "mess.h"
#include <stdlib.h>
#include <string.h>

static void print_layout(void)
{
    printf("sizeof(char)=%zu int=%zu float=%zu double=%zu MealRecord=%zu\n",
           sizeof(char), sizeof(int), sizeof(float), sizeof(double),
           sizeof(MealRecord));
    printf("offsetof: id=%zu name=%zu meal=%zu qty=%zu rate=%zu\n",
           offsetof(MealRecord, id), offsetof(MealRecord, name),
           offsetof(MealRecord, meal), offsetof(MealRecord, qty),
           offsetof(MealRecord, rate));
}

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "mess.txt";
    static Bill table[TABLE_SIZE];
    MealRecord *r;
    Parallel p;
    size_t rejected, n;

    if (argc > 2 && strcmp(argv[2], "--layout") == 0) {
        print_layout();
        return 0;
    }
    n = load_records(path, &r, &rejected, 1);
    printf("Records read: %zu, lines rejected: %zu\n", n, rejected);
    print_raw(r, n);
    printf("\n-- Bills (array of structures) --\n");
    bills_aos(r, n, table);
    print_bills(table);
    if (!to_parallel(r, n, &p)) return 1;
    printf("\n-- Bills (parallel arrays) --\n");
    bills_soa(&p, table);
    print_bills(table);
    free_parallel(&p);
    free(r);
    return 0;
}
