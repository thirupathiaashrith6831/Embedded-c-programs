#include <stdio.h>
#include <stdint.h>

#define ADC_RESOLUTION_BITS 12U
#define ADC_MAX_READING ((1U << ADC_RESOLUTION_BITS) - 1U)

int main(void)
{
    /* A 12-bit ADC produces values from 0 through 4095. */
    uint16_t adc_reading = 3000U;

    printf("ADC resolution: %u bits\n", ADC_RESOLUTION_BITS);
    printf("Maximum ADC reading: %u\n", ADC_MAX_READING);
    printf("Stored ADC reading: %u\n", (unsigned int)adc_reading);

    if ((unsigned int)adc_reading <= ADC_MAX_READING)
    {
        printf("The reading is within the 12-bit ADC range.\n");
    }
    else
    {
        printf("The reading is outside the 12-bit ADC range.\n");
    }

    return 0;
}
