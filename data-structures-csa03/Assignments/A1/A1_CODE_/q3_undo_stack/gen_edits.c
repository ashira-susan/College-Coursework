/* Writes 10,000 action codes mixed with random "U n" undo lines. */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    FILE *f = fopen("edits.txt", "w");
    int i;
    if (!f) return 1;
    srand(2026);
    for (i = 0; i < 10000; i++) {
        fprintf(f, "%d\n", 100 + rand() % 900);
        if (rand() % 20 == 0) fprintf(f, "U %d\n", 1 + rand() % 8);
    }
    fclose(f);
    return 0;
}
