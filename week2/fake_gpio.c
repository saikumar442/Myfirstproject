
#include <stdio.h>
#include <stdint.h>

// =====================================
// METHOD 1: Using uint32_t register
// =====================================

// Set a GPIO pin
int gpio_set(uint32_t *gpio, unsigned int pin)
{
    if (pin >= 32)
        return -1;

    *gpio |= (UINT32_C(1) << pin);
    return 0;
}

// Clear a GPIO pin
int gpio_clear(uint32_t *gpio, unsigned int pin)
{
    if (pin >= 32)
        return -1;

    *gpio &= ~(UINT32_C(1) << pin);
    return 0;
}

// Read a GPIO pin
int gpio_read(uint32_t gpio, unsigned int pin)
{
    if (pin >= 32)
        return -1;

    return (int)((gpio >> pin) & 1U);
}

// =====================================
// METHOD 2: Using structure of bit fields
// =====================================

typedef struct
{
    unsigned int pin0  : 1;
    unsigned int pin1  : 1;
    unsigned int pin2  : 1;
    unsigned int pin3  : 1;
    unsigned int pin4  : 1;
    unsigned int pin5  : 1;
    unsigned int pin6  : 1;
    unsigned int pin7  : 1;
    unsigned int pin8  : 1;
    unsigned int pin9  : 1;
    unsigned int pin10 : 1;
    unsigned int pin11 : 1;
    unsigned int pin12 : 1;
    unsigned int pin13 : 1;
    unsigned int pin14 : 1;
    unsigned int pin15 : 1;
    unsigned int pin16 : 1;
    unsigned int pin17 : 1;
    unsigned int pin18 : 1;
    unsigned int pin19 : 1;
    unsigned int pin20 : 1;
    unsigned int pin21 : 1;
    unsigned int pin22 : 1;
    unsigned int pin23 : 1;
    unsigned int pin24 : 1;
    unsigned int pin25 : 1;
    unsigned int pin26 : 1;
    unsigned int pin27 : 1;
    unsigned int pin28 : 1;
    unsigned int pin29 : 1;
    unsigned int pin30 : 1;
    unsigned int pin31 : 1;

} GPIO_Bits;

// Union for demonstration of both views
typedef union
{
    uint32_t value;
    GPIO_Bits bits;

} GPIO_Register;

// List of all 32 pins
#define GPIO_PINS(X) \
    X(0)  X(1)  X(2)  X(3)  \
    X(4)  X(5)  X(6)  X(7)  \
    X(8)  X(9)  X(10) X(11) \
    X(12) X(13) X(14) X(15) \
    X(16) X(17) X(18) X(19) \
    X(20) X(21) X(22) X(23) \
    X(24) X(25) X(26) X(27) \
    X(28) X(29) X(30) X(31)

// Set using bit fields
int gpio_set_bf(GPIO_Register *gpio, unsigned int pin)
{
    switch (pin)
    {
#define SET_CASE(n) case n: gpio->bits.pin##n = 1U; break;
        GPIO_PINS(SET_CASE)
#undef SET_CASE

        default:
            return -1;
    }

    return 0;
}

// Clear using bit fields
int gpio_clear_bf(GPIO_Register *gpio, unsigned int pin)
{
    switch (pin)
    {
#define CLEAR_CASE(n) case n: gpio->bits.pin##n = 0U; break;
        GPIO_PINS(CLEAR_CASE)
#undef CLEAR_CASE

        default:
            return -1;
    }

    return 0;
}

// Read using bit fields
int gpio_read_bf(GPIO_Register *gpio, unsigned int pin)
{
    switch (pin)
    {
#define READ_CASE(n) case n: return (int)gpio->bits.pin##n;
        GPIO_PINS(READ_CASE)
#undef READ_CASE

        default:
            return -1;
    }
}

// Print 32-bit binary value
void print_binary(uint32_t value)
{
    for (int i = 31; i >= 0; i--)
    {
        printf("%u", (unsigned int)((value >> i) & 1U));

        if (i % 4 == 0)
            printf(" ");
    }

    printf("\n");
}

// =====================================
// MAIN FUNCTION
// =====================================

int main(void)
{
    uint32_t gpio = 0;

    printf("===== METHOD 1: uint32_t =====\n");

    gpio_set(&gpio, 3);
    gpio_set(&gpio, 5);

    printf("After setting pins 3 and 5:\n");
    print_binary(gpio);

    gpio_clear(&gpio, 3);

    printf("After clearing pin 3:\n");
    print_binary(gpio);

    printf("Read pin 5 = %d\n", gpio_read(gpio, 5));
    printf("Read pin 3 = %d\n", gpio_read(gpio, 3));

    // Method 2
    GPIO_Register bf = { .value = 0 };

    printf("\n===== METHOD 2: Bit Fields =====\n");

    gpio_set_bf(&bf, 3);
    gpio_set_bf(&bf, 5);

    printf("After setting pins 3 and 5:\n");
    print_binary(bf.value);

    gpio_clear_bf(&bf, 3);

    printf("After clearing pin 3:\n");
    print_binary(bf.value);

    printf("Read pin 5 = %d\n", gpio_read_bf(&bf, 5));
    printf("Read pin 3 = %d\n", gpio_read_bf(&bf, 3));

    return 0;
}
