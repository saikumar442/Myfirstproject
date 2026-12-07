
#include <stdio.h>
#include <stdint.h>

// =====================================
// TASK A: Combine MSB and LSB
// =====================================

uint16_t combine_bytes(uint8_t msb, uint8_t lsb)
{
    return ((uint16_t)msb << 8) | (uint16_t)lsb;
}

// =====================================
// TASK B: Split uint32_t into 4 bytes
// =====================================

void split_bytes(uint32_t value, uint8_t bytes[4])
{
    bytes[0] = (uint8_t)(value >> 24);
    bytes[1] = (uint8_t)(value >> 16);
    bytes[2] = (uint8_t)(value >> 8);
    bytes[3] = (uint8_t)value;
}

// =====================================
// TASK C: Find system endianness using union
// =====================================

typedef union
{
    uint32_t value;
    uint8_t bytes[4];

} EndianCheck;

int main(void)
{
    // TASK A
    printf("===== TASK A: COMBINE MSB AND LSB =====\n");

    uint8_t msb = 0x12;
    uint8_t lsb = 0x34;

    uint16_t result = combine_bytes(msb, lsb);

    printf("MSB = 0x%02X\n", msb);
    printf("LSB = 0x%02X\n", lsb);
    printf("Combined 16-bit value = 0x%04X\n", result);


    // TASK B
    printf("\n===== TASK B: SPLIT 32-BIT VALUE =====\n");

    uint32_t number = 0x12345678;
    uint8_t bytes[4];

    split_bytes(number, bytes);

    printf("Original value = 0x%08X\n", (unsigned int)number);

    for (int i = 0; i < 4; i++)
    {
        printf("Byte %d = 0x%02X\n", i + 1, bytes[i]);
    }


    // TASK C
    printf("\n===== TASK C: ENDIANNESS CHECK =====\n");

    EndianCheck check;

    check.value = 0x12345678;

    printf("Original value = 0x%08X\n",
           (unsigned int)check.value);

    printf("Memory byte order:\n");

    for (int i = 0; i < 4; i++)
    {
        printf("Byte %d = 0x%02X\n",
               i + 1, check.bytes[i]);
    }

    if (check.bytes[0] == 0x78)
    {
        printf("System is LITTLE-ENDIAN\n");
    }
    else if (check.bytes[0] == 0x12)
    {
        printf("System is BIG-ENDIAN\n");
    }
    else
    {
        printf("Unknown byte order\n");
    }

    return 0;
}
