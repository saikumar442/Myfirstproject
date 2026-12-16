# ESP32 GPIO Pin Limitations and Safety

## Board
Classic ESP32 (ESP32 DevKit / ESP32-WROOM-32 family)

## 1. Input-only GPIO pins

The following GPIO pins support input only. They cannot be used as digital outputs.

| GPIO | Pin name | Limitation |
|---|---|---|
| GPIO34 | VDET_1 | Input only |
| GPIO35 | VDET_2 | Input only |
| GPIO36 | SENSOR_VP | Input only |
| GPIO37 | SENSOR_CAPP | Input only |
| GPIO38 | SENSOR_CAPN | Input only |
| GPIO39 | SENSOR_VN | Input only |

Important:
- These pins do not have output drivers.
- They do not have internal pull-up or pull-down resistors.
- Use an external pull-up or pull-down resistor when required.

## 2. Strapping pins (boot-sensitive pins)

Strapping pins are sampled by the ESP32 during startup or reset. Incorrect external connections can cause boot problems.

| GPIO | Default level | Purpose |
|---|---|---|
| GPIO0 | HIGH | Boot mode selection |
| GPIO2 | LOW | Boot mode selection |
| GPIO5 | HIGH | Timing configuration |
| GPIO12 (MTDI) | LOW | Flash supply voltage configuration |
| GPIO15 (MTDO) | HIGH | Boot message configuration |

Important precautions:
- Avoid connecting circuits that force the wrong logic level during startup.
- GPIO0 LOW during reset can enter download mode.
- GPIO12 HIGH during reset can select an unsuitable flash supply voltage on some boards.
- These pins can be used as normal GPIOs after startup, but external circuits must not interfere with boot.

## 3. Maximum GPIO current

According to the ESP32 datasheet DC characteristics:

| Electrical characteristic | Datasheet value |
|---|---:|
| HIGH-level source current, CPU/RTC power domains | 40 mA typical test point |
| HIGH-level source current, SDIO power domain | 20 mA typical test point |
| LOW-level sink current | 28 mA typical test point |

These are electrical-characteristic test values, NOT recommended continuous operating-current limits for every GPIO.

For safer circuit design:
- Keep GPIO load current low; use approximately 12 mA or less as a conservative design target.
- Always use a suitable resistor with an LED.
- Use a transistor or MOSFET driver for motors, relays, and other high-current loads.
- Never connect a motor or high-current load directly to an ESP32 GPIO.
- Check the total board and power-supply current limits too.

## 4. Other pins to avoid

GPIO6 to GPIO11 are normally connected to the ESP32's SPI flash.

Avoid using these pins for general-purpose inputs or outputs because they are required for flash communication.

## 5. Safer GPIO choices

For ordinary GPIO projects, commonly used choices include:

GPIO4, GPIO16, GPIO17, GPIO18, GPIO19, GPIO21, GPIO22, GPIO23, GPIO25, GPIO26, GPIO27, GPIO32 and GPIO33.

Always check your specific development-board pinout before connecting hardware.

## 6. Summary

- Input-only pins: GPIO34, GPIO35, GPIO36, GPIO37, GPIO38 and GPIO39.
- Strapping pins: GPIO0, GPIO2, GPIO5, GPIO12 and GPIO15.
- GPIO6–GPIO11: normally reserved for flash.
- Use low GPIO currents and external driver circuits for larger loads.
- Check boot-time pin states before connecting external circuits.

## 7. Official references

1. Espressif ESP32 Datasheet:
   https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf

2. ESP32 Hardware Design Guidelines:
   https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32/schematic-checklist.html

3. ESP-IDF GPIO Documentation:
   https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/peripherals/gpio.html
