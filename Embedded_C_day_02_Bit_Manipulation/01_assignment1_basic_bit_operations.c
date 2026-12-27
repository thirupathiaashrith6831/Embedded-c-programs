/*
 * Embedded C - Session 2
 * Assignment 1: SET, CLEAR, TOGGLE and READ
 *
 * This is a host-PC practice program. It uses a normal uint8_t variable,
 * not an STM32 hardware register.
 */

#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t reg = 0x00U;

    /* 1. SET Bit 2 */
    reg |= (uint8_t)(1U << 2U);
    printf("After SET Bit 2:  decimal=%u, hex=0x%02X\n",
           (unsigned int)reg, (unsigned int)reg);

    /* 2. SET Bit 5 */
    reg |= (uint8_t)(1U << 5U);
    printf("After SET Bit 5:  decimal=%u, hex=0x%02X\n",
           (unsigned int)reg, (unsigned int)reg);

    /* 3. CLEAR Bit 2 */
    reg &= (uint8_t)~(1U << 2U);
    printf("After CLEAR Bit 2: decimal=%u, hex=0x%02X\n",
           (unsigned int)reg, (unsigned int)reg);

    /* 4. TOGGLE Bit 5 */
    reg ^= (uint8_t)(1U << 5U);
    printf("After TOGGLE Bit 5: decimal=%u, hex=0x%02X\n",
           (unsigned int)reg, (unsigned int)reg);

    /* 5. READ Bit 5 without changing reg */
    if ((reg & (uint8_t)(1U << 5U)) != 0U)
    {
        printf("Bit 5 is SET\n");
    }
    else
    {
        printf("Bit 5 is CLEAR\n");
    }

    return 0;
}
