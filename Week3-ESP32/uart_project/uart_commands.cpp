
#include <Arduino.h>

#define LED_PIN 2

String command = "";

void setup()
{
    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println("ESP32 UART Command Handler");
    Serial.println("Available commands:");
    Serial.println("led_on");
    Serial.println("led_off");
    Serial.println("status");
}

void loop()
{
    if (Serial.available() > 0)
    {
        command = Serial.readStringUntil('\n');
        command.trim();

        if (command == "led_on")
        {
            digitalWrite(LED_PIN, HIGH);
            Serial.println("LED is ON");
        }
        else if (command == "led_off")
        {
            digitalWrite(LED_PIN, LOW);
            Serial.println("LED is OFF");
        }
        else if (command == "status")
        {
            if (digitalRead(LED_PIN) == HIGH)
            {
                Serial.println("LED STATUS: ON");
            }
            else
            {
                Serial.println("LED STATUS: OFF");
            }
        }
        else
        {
            Serial.println("Invalid command");
        }
    }
}
