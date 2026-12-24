# Embedded C — Day 1: Foundations and Bitwise Operations

This repository contains the practical programs completed during Day 1 of my Embedded C learning roadmap, with an STM32/Embedded Firmware focus.

## Topics covered

- C program structure and `main()`
- Variables and fixed-width integer types from `<stdint.h>`
- `printf()` output and format specifiers
- `scanf()` input and input validation
- `if`, `else if`, and `else`
- 12-bit ADC range and choosing a suitable storage type
- Decimal-to-binary representation
- `uint8_t` unsigned wraparound
- Bitwise AND, OR, XOR, left shift, and right shift
- Setting, toggling, and clearing individual bits
- Logical AND (`&&`) versus bitwise AND (`&`)

## Source files

| File | What it demonstrates |
|---|---|
| `01_variables_and_data_types.c` | Declares and prints `uint8_t`, `uint16_t`, and `float` variables. |
| `02_led_status_if_else.c` | Reads an LED state and uses conditions to display ON/OFF/invalid input. |
| `03_adc_range_and_data_type.c` | Calculates the maximum value of a 12-bit ADC and stores a sample in `uint16_t`. |
| `04_decimal_to_8bit_binary.c` | Prints decimal examples as 8-bit binary values. |
| `05_uint8_overflow.c` | Demonstrates unsigned 8-bit wraparound from 255 to 0. |
| `06_bitwise_operators.c` | Demonstrates AND, OR, XOR, left shift, and right shift. |
| `07_set_toggle_clear_bits.c` | Sets, toggles, and clears bit 3; also checks that clearing one bit preserves another. |
| `08_logical_vs_bitwise_and.c` | Compares logical AND and bitwise AND. |

## Expected outputs

### 1. Variables and data types

```text
Age: 20
Temperature: 55.5 C
ADC reading: 3000
LED state: 1
```

### 2. LED status

Run the program and enter a value:

- Input `1` → `LED is ON`
- Input `0` → `LED is OFF`
- Input `5` → `Incorrect input: enter only 0 or 1.`

The program uses an `int` with `scanf("%d", &led_state)` because `%d` expects an `int *`. Do not pass the address of a `uint8_t` to `%d`.

### 3. ADC range and data type

```text
ADC resolution: 12 bits
Maximum ADC reading: 4095
Stored ADC reading: 3000
The reading is within the 12-bit ADC range.
```

A 12-bit ADC produces values from 0 to \(2^{12}-1 = 4095\). `uint16_t` can represent the full range. `uint8_t` cannot represent values above 255.

### 4. Decimal to 8-bit binary

```text
Decimal 5 = 00000101 (8-bit binary)
Decimal 10 = 00001010 (8-bit binary)
Decimal 13 = 00001101 (8-bit binary)
Decimal 18 = 00010010 (8-bit binary)
Decimal 25 = 00011001 (8-bit binary)
Decimal 50 = 00110010 (8-bit binary)
```

### 5. `uint8_t` overflow / wraparound

```text
Before increment: 255
After increment: 0
```

### 6. Bitwise operators

```text
a = 5, b = 2
a & b  (AND):        0
a | b  (OR):         7
a ^ b  (XOR):        7
a << b (left shift): 20
a >> b (right shift):1
```

### 7. Set, toggle, and clear bits

```text
After SET: 8
After TOGGLE: 0
After CLEAR: 0
Clear bit 3 from 12; remaining value: 4
```

### 8. Logical AND versus bitwise AND

```text
a && b (logical AND): 1
a & b (bitwise AND): 0
```

## Important bit-manipulation patterns

Assuming `mask` contains a `1` at the bit position to modify:

```c
reg |= mask;   /* Set selected bit(s). */
reg &= ~mask;  /* Clear selected bit(s). */
reg ^= mask;   /* Toggle selected bit(s). */
reg & mask;    /* Test selected bit(s). */
```

For bit 3, the mask is created with:

```c
uint8_t mask = (uint8_t)(1U << 3U);
```

## Compile and run

Each `.c` file has its own `main()` function, so compile and run **one source file at a time**.

Using GCC:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic 01_variables_and_data_types.c -o variables
./variables
```

Replace the source filename and executable name for the other exercises. For example:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic 07_set_toggle_clear_bits.c -o bit_demo
./bit_demo
```

These are standard C practice programs that demonstrate concepts used in embedded development. They do not directly access STM32 hardware; the register examples are conceptual practice on ordinary variables. Actual STM32 peripheral-register work will be done in the STM32 project environment.

## Learning note

I wrote and tested these exercises while learning Embedded C. The aim is to understand each statement, explain the result, and be able to write and debug the code independently rather than only copy it.
