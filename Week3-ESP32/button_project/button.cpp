
#include <Arduino.h>

#define BUTTON_PIN 27

int lastButtonState = HIGH;

void setup()
{
    Serial.begin(115200);
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.println("Button test started");
}

void loop()
{
    int buttonState = digitalRead(BUTTON_PIN);

    if (buttonState != lastButtonState)
    {
        if (buttonState == LOW)
        {
            Serial.println("BUTTON PRESSED");
        }
        else
        {
            Serial.println("BUTTON RELEASED");
        }

        lastButtonState = buttonState;
    }
}