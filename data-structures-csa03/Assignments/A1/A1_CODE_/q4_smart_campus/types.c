/* Tasks 1 and 9: ranges, wrap-around and floating-point comparison. */
#include <float.h>
#include <limits.h>
#include <stdio.h>

int main(void)
{
    unsigned char c = UCHAR_MAX;
    unsigned int u = UINT_MAX;
    double d = 0.1 + 0.2;
    float f = 0.1f + 0.2f;

    printf("%-7s %5s %22s %22s\n", "TYPE", "BYTES", "MIN", "MAX");
    printf("%-7s %5zu %22d %22d\n", "char", sizeof(char), CHAR_MIN, CHAR_MAX);
    printf("%-7s %5zu %22d %22d\n", "short", sizeof(short), SHRT_MIN, SHRT_MAX);
    printf("%-7s %5zu %22d %22d\n", "int", sizeof(int), INT_MIN, INT_MAX);
    printf("%-7s %5zu %22ld %22ld\n", "long", sizeof(long), LONG_MIN, LONG_MAX);
    printf("%-7s %5zu %22e %22e\n", "float", sizeof(float), FLT_MIN, FLT_MAX);
    printf("%-7s %5zu %22e %22e\n", "double", sizeof(double), DBL_MIN, DBL_MAX);

    c = (unsigned char)(c + 1);
    u = u + 1u;
    printf("unsigned char 255 + 1     = %u\n", (unsigned)c);
    printf("unsigned int %u + 1 = %u\n", UINT_MAX, u);
    printf("0.1+0.2==0.3 in double: %s (sum %.17f)\n",
           d == 0.3 ? "true" : "false", d);
    printf("0.1+0.2==0.3 in float : %s (sum %.9f)\n",
           f == 0.3f ? "true" : "false", f);
    return 0;
}
