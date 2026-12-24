#include <stdio.h>

int main(void)
{
    int a = 5;
    int b = 2;

    /* Logical AND checks whether both operands are nonzero (true). */
    printf("a && b (logical AND): %d\n", a && b);

    /* Bitwise AND compares corresponding bits of the operands. */
    printf("a & b (bitwise AND): %d\n", a & b);

    return 0;
}
