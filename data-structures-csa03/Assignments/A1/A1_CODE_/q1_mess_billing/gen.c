/* Generates mess_10.txt, mess_1000.txt and mess_10000.txt (fixed seed). */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const int sizes[] = {10, 1000, 10000};
    const char meals[] = "BLD";
    const double rates[] = {35.0, 60.0, 50.0};
    int s, i;
    srand(316);
    for (s = 0; s < 3; s++) {
        char path[32];
        FILE *f;
        snprintf(path, sizeof path, "mess_%d.txt", sizes[s]);
        f = fopen(path, "w");
        if (!f) return 1;
        for (i = 0; i < sizes[s]; i++) {
            int id = 1000 + rand() % 200;
            int m = rand() % 3;
            int q = 1 + rand() % 3;
            fprintf(f, "%d Res%d %c %d %.2f\n", id, id, meals[m], q, rates[m]);
        }
        fclose(f);
    }
    return 0;
}
