# Embedded C - Session 2: Bit Manipulation and STM32 GPIO Registers

**Board:** STM32 NUCLEO-F446RE  
**Language:** Embedded C  
**Topics:** Bitwise operators, SET/CLEAR/TOGGLE/READ, masks, shifts, memory-mapped registers, GPIO clock enable, MODER, ODR and BSRR.

## What I learned

- `|` (OR) can set selected bits when used with a mask.
- `&` (AND) combined with an inverted mask can clear selected bits.
- `^` (XOR) toggles selected bits.
- `reg & mask` checks selected bit(s) without modifying the original register.
- `1U << n` creates a mask with bit `n` set.
- `3U` is decimal 3 and binary `11`; it is used here to create a two-bit mask.
- A GPIO pin's STM32F446 `MODER` field uses two bits per pin.
- `GPIOx_ODR` is the read/write output data register.
- `GPIOx_BSRR` is a write-only command register for atomic set/reset of output bits.

## Files

| File | Purpose |
|---|---|
| `01_assignment1_basic_bit_operations.c` | SET Bit 2, SET Bit 5, CLEAR Bit 2, TOGGLE Bit 5, READ Bit 5. |
| `02_assignment2_masks_and_shifts.c` | Starts from `0x2D`, sets Bit 4, clears Bit 2, toggles Bit 0 and reads Bit 5. |
| `03_direct_register_led_main.c` | `main()` example to blink the NUCLEO-F446RE onboard LD2 LED on PA5 using direct registers. |

## Expected results

### Assignment 1

Starting value: `0x00` (`0000 0000`)

| Step | Binary | Decimal | Hex |
|---|---:|---:|---:|
| Initial | `0000 0000` | 0 | `0x00` |
| SET Bit 2 | `0000 0100` | 4 | `0x04` |
| SET Bit 5 | `0010 0100` | 36 | `0x24` |
| CLEAR Bit 2 | `0010 0000` | 32 | `0x20` |
| TOGGLE Bit 5 | `0000 0000` | 0 | `0x00` |
| READ Bit 5 | CLEAR | — | — |

### Assignment 2

Starting value: `0x2D` (`0010 1101`, decimal 45)

| Step | Binary | Decimal | Hex |
|---|---:|---:|---:|
| Initial | `0010 1101` | 45 | `0x2D` |
| SET Bit 4 | `0011 1101` | 61 | `0x3D` |
| CLEAR Bit 2 | `0011 1001` | 57 | `0x39` |
| TOGGLE Bit 0 | `0011 1000` | 56 | `0x38` |
| READ Bit 5 | SET | — | — |

## STM32F446RE direct-register LED practical

The NUCLEO-F446RE onboard green user LED LD2 is connected to PA5. The practical completed successfully: LD2 blinked with a 500 ms ON interval and a 500 ms OFF interval.

### Register operations used

```c
/* Enable GPIOA clock: RCC_AHB1ENR.GPIOAEN is bit 0. */
RCC->AHB1ENR |= (1U << 0U);

/* PA5 uses MODER bits 11:10. First clear both bits, then write 01. */
GPIOA->MODER &= ~(3U << 10U);
GPIOA->MODER |=  (1U << 10U);

/* Set PA5: BSRR lower half, bit 5. */
GPIOA->BSRR = (1U << 5U);

/* Reset PA5: BSRR upper half, bit 16 + pin number 5 = bit 21. */
GPIOA->BSRR = (1U << 21U);
```

### Why BSRR uses bits 5 and 21 for PA5

- `BSRR[15:0]` are set commands: bit `n` sets output pin `n`.
- `BSRR[31:16]` are reset commands: bit `16+n` resets output pin `n`.
- Therefore, PA5 SET uses bit `5`; PA5 RESET uses bit `16+5 = 21`.
- Writing bit `16` resets PA0, not PA5. Writing bit `0` sets PA0, not PA5.
- A zero in a BSRR command bit causes no action.

### ODR compared with BSRR

- `GPIOA->ODR` is the read/write output data register. Its bit `n` represents the output latch for pin `n`.
- `GPIOA->BSRR` is a write-only command register. Lower-half ones set corresponding ODR bits; upper-half ones reset corresponding ODR bits. It provides atomic individual-pin set/reset without a software read-modify-write sequence.
- For that reason, use `GPIOA->BSRR = mask;` for a single pin set/reset command. Do not use `|=` on BSRR; it is a write-only command register.
- To sample the actual electrical level at a pin, use `GPIOA->IDR`, not ODR. ODR reads the output latch; IDR reads the pin input path.

## How register bit positions were identified

These positions are taken from ST's STM32F446 reference manual (RM0390), not guessed:

1. **RCC_AHB1ENR bit 0** is named `GPIOAEN`; setting it enables the GPIOA clock.
2. **GPIOA_MODER** has two bits for each pin. Pin `n` uses bit positions `[2n+1:2n]`; PA5 therefore uses bits `[11:10]`.
3. The MODER encoding is `00` input, `01` general-purpose output, `10` alternate function, and `11` analog.
4. BSRR lower bits `[15:0]` set pins; upper bits `[31:16]` reset pins.

Official reference: [ST STM32F446 Reference Manual RM0390](https://www.st.com/resource/en/reference_manual/dm00135183.pdf)

Relevant sections: RCC_AHB1ENR (RCC chapter); GPIO registers, especially GPIOx_MODER, GPIOx_ODR and GPIOx_BSRR (GPIO chapter).

## How to use these files

### PC practice programs

Compile either assignment independently with a C compiler, for example:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic 01_assignment1_basic_bit_operations.c -o assignment1
./assignment1

gcc -std=c11 -Wall -Wextra -Wpedantic 02_assignment2_masks_and_shifts.c -o assignment2
./assignment2
```

### STM32CubeIDE project

`03_direct_register_led_main.c` contains the `main()` example used for the board practical. In a CubeIDE project configured for NUCLEO-F446RE:

1. Keep the generated project startup files and generated `SystemClock_Config()` implementation.
2. Replace the generated `main()` with the `main()` shown in `03_direct_register_led_main.c` (or copy its body into the generated `main.c`).
3. Do not call `MX_GPIO_Init()` for this exercise because PA5 is configured directly in code.
4. Build and flash the project.

This file is a `main()` example for the generated project; do not add it as a second source file beside an existing `main.c`.

## Important learning note

This session uses HAL for startup/time delay (`HAL_Init()` and `HAL_Delay()`) and direct register access for GPIO clock, pin mode and output control. Both HAL-based development and direct-register understanding are important; later lessons will practise both approaches and explain when each is appropriate.
