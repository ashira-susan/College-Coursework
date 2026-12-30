/* Q1 Task 12: padding under different member orders. */
#include <stdio.h>

struct Original { int id; char name[30]; char meal; int qty; double rate; };
struct OrderA   { char meal; double rate; int id; char name[30]; int qty; };
struct OrderB   { char name[30]; double rate; char meal; int id; int qty; };
struct OrderC   { double rate; int id; int qty; char name[30]; char meal; };

#define DATA (sizeof(int) + 30 + sizeof(char) + sizeof(int) + sizeof(double))
#define ROW(label, type, order) \
    printf("%-9s %-24s %6zu %7zu\n", label, order, sizeof(type), \
           sizeof(type) - DATA)

int main(void)
{
    printf("%-9s %-24s %6s %7s\n", "LAYOUT", "MEMBER_ORDER", "SIZEOF",
           "PADDING");
    ROW("Original", struct Original, "id,name,meal,qty,rate");
    ROW("OrderA", struct OrderA, "meal,rate,id,name,qty");
    ROW("OrderB", struct OrderB, "name,rate,meal,id,qty");
    ROW("OrderC", struct OrderC, "rate,id,qty,name,meal");
    return 0;
}
