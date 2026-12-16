
#include <stdint.h>
#include <stdio.h>

// SHT31 CRC-8 calculation
uint8_t sht31_crc8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0xFF;

    for (uint8_t i = 0; i < len; i++)
    {
        crc ^= data[i];

        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc & 0x80)
            {
                crc = (crc << 1) ^ 0x31;
            }
            else
            {
                crc <<= 1;
            }
        }
    }

    return crc;
}

int main(void)
{
    uint8_t test_data[] = {0xBE, 0xEF};

    uint8_t result = sht31_crc8(test_data, 2);

    printf("Calculated CRC: 0x%02X\n", result);

    if (result == 0x92)
    {
        printf("CRC TEST PASSED!\n");
    }
    else
    {
        printf("CRC TEST FAILED!\n");
    }

    return 0;
}
