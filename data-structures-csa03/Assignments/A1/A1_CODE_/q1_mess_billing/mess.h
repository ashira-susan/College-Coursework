#ifndef MESS_H
#define MESS_H
#include <stddef.h>
#include <stdio.h>

typedef struct MealRecord {
    int    id;
    char   name[30];
    char   meal;        /* 'B', 'L' or 'D' */
    int    qty;
    double rate;
} MealRecord;

typedef struct {        /* parallel-array (structure of arrays) layout */
    int    *ids;
    char  (*names)[30];
    char   *meals;
    int    *qty;
    double *rate;
    size_t  n;
} Parallel;

typedef struct { int id; char name[30]; double total; } Bill;

#define TABLE_SIZE 2048  /* hash table slots for student totals */

size_t load_records(const char *path, MealRecord **out, size_t *rejected,
                    int verbose);
int    to_parallel(const MealRecord *r, size_t n, Parallel *p);
void   free_parallel(Parallel *p);
size_t bills_aos(const MealRecord *r, size_t n, Bill *table);
size_t bills_soa(const Parallel *p, Bill *table);
void   print_raw(const MealRecord *r, size_t n);
void   print_bills(const Bill *table);
#endif
