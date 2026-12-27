/*
 * Embedded C - Session 2
 * Assignment 2: Bit masks, positions and shifting
 *
 * This is a host-PC practice program. It uses a normal uint8_t variable,
 * not an STM32 hardware register.
 */

#include <stdio.h>
#include <stdint.h>

static void print_register(const char *label, uint8_t value)
{
    printf("%s: decimal=%u, hex=0x%02X\n",
           label, (unsigned int)value, (unsigned int)value);
}

int main(void)
{
    uint8_t reg = 0x2DU; /* Binary: 0010 1101; decimal: 45 */

    print_register("Initial register", reg);

    /* 1. SET Bit 4 */
    reg |= (uint8_t)(1U << 4U);
    print_register("After SET Bit 4", reg);

    /* 2. CLEAR Bit 2 */
    reg &= (uint8_t)~(1U << 2U);
    print_register("After CLEAR Bit 2", reg);

    /* 3. TOGGLE Bit 0 */
    reg ^= (uint8_t)(1U << 0U);
    print_register("After TOGGLE Bit 0", reg);

    /* 4. READ Bit 5 without changing reg */
    if ((reg & (uint8_t)(1U << 5U)) != 0U)
    {
        printf("Bit 5 is SET\n");
    }
    else
    {
        printf("Bit 5 is CLEAR\n");
    }

    print_register("Final register", reg);

    return 0;
}
