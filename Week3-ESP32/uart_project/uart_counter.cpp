
#include <Arduino.h>

unsigned long previousMillis = 0;
const unsigned long interval = 1000;

uint32_t counter = 0;

void setup()
{
    Serial.begin(115200);
    Serial.println("UART Counter Started");
}

void loop()
{
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= interval)
    {
        previousMillis = currentMillis;

        counter++;

        Serial.print("Counter: ");
        Serial.println(counter);
    }
}
