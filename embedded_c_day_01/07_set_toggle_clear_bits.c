#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t reg = 0U;
    const uint8_t bit3_mask = (uint8_t)(1U << 3U);

    /* SET bit 3: OR with a mask that contains a 1 at bit 3. */
    reg |= bit3_mask;
    printf("After SET: %u\n", (unsigned int)reg);

    /* TOGGLE bit 3: XOR changes the selected bit. */
    reg ^= bit3_mask;
    printf("After TOGGLE: %u\n", (unsigned int)reg);

    /* Set it again so that the CLEAR operation can be demonstrated. */
    reg |= bit3_mask;

    /* CLEAR bit 3: AND with the inverse of the mask. */
    reg &= (uint8_t)~bit3_mask;
    printf("After CLEAR: %u\n", (unsigned int)reg);

    /* Extra check: clearing bit 3 must preserve bit 2. */
    reg = 12U; /* Binary: 00001100 (bits 3 and 2 are set). */
    reg &= (uint8_t)~bit3_mask;
    printf("Clear bit 3 from 12; remaining value: %u\n", (unsigned int)reg);

    return 0;
}
