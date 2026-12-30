/* Deliberately does not compile: the struct is opaque here. */
#include "stack.h"

int main(void)
{
    Stack *s = st_create();
    return (int)s->top;
}
