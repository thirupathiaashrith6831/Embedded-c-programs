#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t number = 255U;

    printf("Before increment: %u\n", (unsigned int)number);

    /* The addition is promoted to int, then converted back to uint8_t.
       Converting 256 to uint8_t produces 0 (unsigned modulo conversion). */
    number = (uint8_t)(number + 1U);

    printf("After increment: %u\n", (unsigned int)number);

    return 0;
}
