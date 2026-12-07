
#include <stdio.h>
#include <stdint.h>

// Set a particular bit
#define SET_BIT(reg, bit)    ((reg) |= (1U << (bit)))

// Clear a particular bit
#define CLEAR_BIT(reg, bit)  ((reg) &= ~(1U << (bit)))

// Toggle a particular bit
#define TOGGLE_BIT(reg, bit) ((reg) ^= (1U << (bit)))

// Read a particular bit
#define READ_BIT(reg, bit)   (((reg) >> (bit)) & 1U)

// Write a value into bits 4-6
#define WRITE_BITS_4_6(reg, value) \
    ((reg) = ((reg) & ~(0x7U << 4)) | (((uint32_t)(value) & 0x7U) << 4))

// Print 32-bit number in binary
void print_binary(uint32_t num)
{
    for (int i = 31; i >= 0; i--)
    {
        printf("%u", (unsigned int)((num >> i) & 1U));

        if (i % 4 == 0)
            printf(" ");
    }
    printf("\n");
}

int main(void)
{
    uint32_t reg = 0;

    printf("Initial value:\n");
    print_binary(reg);

    // Set bit 2
    SET_BIT(reg, 2);
    printf("\nAfter SET_BIT(2):\n");
    print_binary(reg);

    // Set bit 5
    SET_BIT(reg, 5);
    printf("\nAfter SET_BIT(5):\n");
    print_binary(reg);

    // Clear bit 2
    CLEAR_BIT(reg, 2);
    printf("\nAfter CLEAR_BIT(2):\n");
    print_binary(reg);

    // Toggle bit 5
    TOGGLE_BIT(reg, 5);
    printf("\nAfter TOGGLE_BIT(5):\n");
    print_binary(reg);

    // Read bit 5
    printf("\nREAD_BIT(5) = %u\n", READ_BIT(reg, 5));

    // Write binary 101 (decimal 5) into bits 4-6
    WRITE_BITS_4_6(reg, 5);
    printf("\nAfter WRITE_BITS_4_6(reg, 5):\n");
    print_binary(reg);

    printf("\nFinal decimal value = %u\n", (unsigned int)reg);

    return 0;
}
