#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t a = 5U; /* Binary: 00000101 */
    uint8_t b = 2U; /* Binary: 00000010 */

    printf("a = %u, b = %u\n", (unsigned int)a, (unsigned int)b);
    printf("a & b  (AND):        %u\n", (unsigned int)(a & b));
    printf("a | b  (OR):         %u\n", (unsigned int)(a | b));
    printf("a ^ b  (XOR):        %u\n", (unsigned int)(a ^ b));
    printf("a << b (left shift): %u\n", (unsigned int)(a << b));
    printf("a >> b (right shift):%u\n", (unsigned int)(a >> b));

    return 0;
}
