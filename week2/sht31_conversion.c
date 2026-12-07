
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    // Example SHT31 sensor bytes
    uint8_t temp_msb = 0x66;
    uint8_t temp_lsb = 0x66;

    uint8_t hum_msb = 0x80;
    uint8_t hum_lsb = 0x00;

    // Combine two bytes into 16-bit raw values
    uint16_t raw_temp =
        ((uint16_t)temp_msb << 8) | temp_lsb;

    uint16_t raw_humidity =
        ((uint16_t)hum_msb << 8) | hum_lsb;

    // METHOD 1: FLOATING-POINT CONVERSION

    float temperature =
        -45.0f + (175.0f * raw_temp / 65535.0f);

    float humidity =
        (100.0f * raw_humidity / 65535.0f);

    // METHOD 2: INTEGER-ONLY CONVERSION
    // Temperature unit: 0.01 degree Celsius
    // Humidity unit: 0.01 percent RH

    int32_t temp_integer =
        -4500 + (17500L * raw_temp + 32767) / 65535;

    int32_t humidity_integer =
        (10000L * raw_humidity + 32767) / 65535;

    // Display results

    printf("----- SHT31 SENSOR CONVERSION -----\n");

    printf("\nRaw Temperature: %u\n", raw_temp);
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
