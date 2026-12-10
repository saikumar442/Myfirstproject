
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

// SHT31 CRC-8 function
uint8_t sht31_crc8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0xFF;

    for (uint8_t i = 0; i < len; i++)
    {
        crc ^= data[i];

        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc & 0x80)
                crc = (crc << 1) ^ 0x31;
            else
                crc <<= 1;
        }
    }

    return crc;
}

// Check temperature and humidity CRC
bool sht31_check_crc(const uint8_t data[6])
{
    uint8_t temp_crc = sht31_crc8(data, 2);
    uint8_t hum_crc = sht31_crc8(&data[3], 2);

    if (temp_crc != data[2])
    {
        printf("Temperature CRC ERROR!\n");
        return false;
    }

    if (hum_crc != data[5])
    {
        printf("Humidity CRC ERROR!\n");
        return false;
    }

    return true;
}

int main(void)
{
    // Six example bytes received from SHT31
    uint8_t data[6] =
    {
        0x66, 0x66, 0x92,  // Temperature + CRC
        0x80, 0x00, 0xA2   // Humidity + CRC
    };

    // STEP 1: CRC validation
    printf("----- SHT31 CRC CHECK -----\n");

    if (!sht31_check_crc(data))
    {
        printf("INVALID DATA: Reading rejected!\n");
        return 1;
    }

    printf("CRC CHECK PASSED!\n");

    // STEP 2: Extract sensor bytes
    uint8_t temp_msb = data[0];
    uint8_t temp_lsb = data[1];

    uint8_t hum_msb = data[3];
    uint8_t hum_lsb = data[4];

    // STEP 3: Combine bytes
    uint16_t raw_temp =
        ((uint16_t)temp_msb << 8) | temp_lsb;

    uint16_t raw_humidity =
        ((uint16_t)hum_msb << 8) | hum_lsb;

    // STEP 4: Floating-point conversion
    float temperature =
        -45.0f + (175.0f * raw_temp / 65535.0f);

    float humidity =
        (100.0f * raw_humidity / 65535.0f);

    // STEP 5: Integer-only conversion
    int32_t temp_integer =
        -4500 + (17500L * raw_temp + 32767) / 65535;

    int32_t humidity_integer =
        (10000L * raw_humidity + 32767) / 65535;

    // STEP 6: Display valid readings
    printf("\n----- SHT31 SENSOR CONVERSION -----\n");

    printf("Raw Temperature: %u\n", raw_temp);
    printf("Raw Humidity   : %u\n", raw_humidity);

    printf("\n--- FLOATING POINT RESULTS ---\n");

    printf("Temperature = %.2f C\n", temperature);
    printf("Humidity    = %.2f %%RH\n", humidity);

    printf("\n--- INTEGER ONLY RESULTS ---\n");

    printf("Temperature = %ld.%02ld C\n",
           (long)(temp_integer / 100),
           (long)(temp_integer % 100));

    printf("Humidity    = %ld.%02ld %%RH\n",
           (long)(humidity_integer / 100),
           (long)(humidity_integer % 100));

    return 0;
}
