#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t age = 20U;
    float temperature_c = 55.5f;
    uint16_t adc_reading = 3000U;
    uint8_t led_state = 1U;

    printf("Age: %u\n", (unsigned int)age);
    printf("Temperature: %.1f C\n", (double)temperature_c);
    printf("ADC reading: %u\n", (unsigned int)adc_reading);
    printf("LED state: %u\n", (unsigned int)led_state);

    return 0;
}
