#include "mess.h"
#include <stdlib.h>
#include <string.h>

/* Returns NULL when the line is valid, otherwise the reason. */
static const char *parse_line(const char *line, MealRecord *m)
{
    char name[128], meal[8], extra[8];
    int id, qty;
    double rate;
    int got = sscanf(line, "%d %127s %7s %d %lf %7s",
                     &id, name, meal, &qty, &rate, extra);
    if (got < 5) return "missing or non-numeric field";
    if (got > 5) return "too many fields";
    if (strlen(name) >= sizeof m->name) return "name longer than 29 chars";
    if (strlen(meal) != 1 || !strchr("BLD", meal[0])) return "bad meal type";
    if (qty < 0) return "negative quantity";
    if (rate < 0) return "negative rate";
    memset(m, 0, sizeof *m);
    m->id = id;
    strcpy(m->name, name);
    m->meal = meal[0];
    m->qty = qty;
    m->rate = rate;
    return NULL;
}

size_t load_records(const char *path, MealRecord **out, size_t *rejected,
                    int verbose)
{
    FILE *f = fopen(path, "r");
    char line[256];
    size_t n = 0, cap = 0, lineno = 0;
    *out = NULL;
    *rejected = 0;
    if (!f) { perror(path); return 0; }
    while (fgets(line, sizeof line, f)) {
        MealRecord m;
        const char *why;
        lineno++;
        why = parse_line(line, &m);
        if (why) {
            (*rejected)++;
            if (verbose) printf("Line %zu rejected: %s\n", lineno, why);
            continue;
        }
        if (n == cap) {
            MealRecord *t;
            cap = cap ? cap * 2 : 16;
            t = realloc(*out, cap * sizeof *t);
            if (!t) break;
            *out = t;
        }
        (*out)[n++] = m;
    }
    fclose(f);
    return n;
}

int to_parallel(const MealRecord *r, size_t n, Parallel *p)
{
    size_t i, m = n ? n : 1;
    p->n = n;
    p->ids = malloc(m * sizeof *p->ids);
    p->names = malloc(m * sizeof *p->names);
    p->meals = malloc(m * sizeof *p->meals);
    p->qty = malloc(m * sizeof *p->qty);
    p->rate = malloc(m * sizeof *p->rate);
    if (!p->ids || !p->names || !p->meals || !p->qty || !p->rate) return 0;
    for (i = 0; i < n; i++) {
        p->ids[i] = r[i].id;
        memcpy(p->names[i], r[i].name, sizeof r[i].name);
        p->meals[i] = r[i].meal;
        p->qty[i] = r[i].qty;
        p->rate[i] = r[i].rate;
    }
    return 1;
}

void free_parallel(Parallel *p)
{
    free(p->ids); free(p->names); free(p->meals);
    free(p->qty); free(p->rate);
}

static size_t slot_of(const Bill *t, int id)
{
    size_t h = (unsigned)id % TABLE_SIZE;
    while (t[h].id != 0 && t[h].id != id) h = (h + 1) % TABLE_SIZE;
    return h;
}

/* Both versions assume positive ids and fewer than TABLE_SIZE students. */
size_t bills_aos(const MealRecord *r, size_t n, Bill *t)
{
    size_t i, students = 0;
    memset(t, 0, TABLE_SIZE * sizeof *t);
    for (i = 0; i < n; i++) {
        size_t h = slot_of(t, r[i].id);
        if (t[h].id == 0) {
            t[h].id = r[i].id;
            memcpy(t[h].name, r[i].name, sizeof t[h].name);
            students++;
        }
        t[h].total += r[i].qty * r[i].rate;
    }
    return students;
}

size_t bills_soa(const Parallel *p, Bill *t)
{
    size_t i, students = 0;
    memset(t, 0, TABLE_SIZE * sizeof *t);
    for (i = 0; i < p->n; i++) {
        size_t h = slot_of(t, p->ids[i]);
        if (t[h].id == 0) {
            t[h].id = p->ids[i];
            memcpy(t[h].name, p->names[i], sizeof t[h].name);
            students++;
        }
        t[h].total += p->qty[i] * p->rate[i];
    }
    return students;
}

void print_raw(const MealRecord *r, size_t n)
{
    size_t i;
    printf("%-6s %-10s %-4s %3s %7s\n", "ID", "NAME", "MEAL", "QTY", "RATE");
    for (i = 0; i < n; i++)
        printf("%-6d %-10s %-4c %3d %7.2f\n",
               r[i].id, r[i].name, r[i].meal, r[i].qty, r[i].rate);
}

static int by_id(const void *a, const void *b)
{
    return ((const Bill *)a)->id - ((const Bill *)b)->id;
}

void print_bills(const Bill *t)
{
    static Bill list[TABLE_SIZE];
    size_t i, k = 0, top = 0;
    for (i = 0; i < TABLE_SIZE; i++)
        if (t[i].id) list[k++] = t[i];
    if (k == 0) { printf("No bills: there are no valid records.\n"); return; }
    qsort(list, k, sizeof *list, by_id);
    printf("%-6s %-10s %9s\n", "ID", "NAME", "TOTAL");
    for (i = 0; i < k; i++) {
        printf("%-6d %-10s %9.2f\n", list[i].id, list[i].name, list[i].total);
        if (list[i].total > list[top].total) top = i;
    }
    printf("Highest bill: %s (%d) Rs %.2f\n",
           list[top].name, list[top].id, list[top].total);
}
