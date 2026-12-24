#include <stdio.h>
#include <stdint.h>

static void print_binary_8bit(uint8_t value)
{
    int bit_position;

    for (bit_position = 7; bit_position >= 0; bit_position--)
    {
        unsigned int bit = ((unsigned int)value >> bit_position) & 1U;
        printf("%u", bit);
    }
}

int main(void)
{
    const uint8_t examples[] = {5U, 10U, 13U, 18U, 25U, 50U};
    const unsigned int count = (unsigned int)(sizeof(examples) / sizeof(examples[0]));
    unsigned int index;

    for (index = 0U; index < count; index++)
    {
        printf("Decimal %u = ", (unsigned int)examples[index]);
        print_binary_8bit(examples[index]);
        printf(" (8-bit binary)\n");
    }

    return 0;
}
