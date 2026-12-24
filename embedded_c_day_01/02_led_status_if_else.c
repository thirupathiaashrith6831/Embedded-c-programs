#include <stdio.h>

int main(void)
{
    int led_state;

    printf("Enter LED state (1 = ON, 0 = OFF): ");

    /* scanf returns the number of successfully read items. */
    if (scanf("%d", &led_state) != 1)
    {
        printf("Invalid input: please enter an integer.\n");
        return 1;
    }

    if (led_state == 1)
    {
        printf("LED is ON\n");
    }
    else if (led_state == 0)
    {
        printf("LED is OFF\n");
    }
    else
    {
        printf("Incorrect input: enter only 0 or 1.\n");
    }

    return 0;
}
