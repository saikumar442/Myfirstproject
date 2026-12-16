
#include <Arduino.h>

#define BUTTON_PIN 27

const unsigned long debounceDelay = 50;

int lastButtonReading = HIGH;
int stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
unsigned long pressCounter = 0;

void setup()
{
    Serial.begin(115200);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    Serial.println("Button Debouncing Started");
    Serial.println("Press the button...");
}

void loop()
{
    int reading = digitalRead(BUTTON_PIN);

    // Detect a change in the raw button reading
    if (reading != lastButtonReading)
    {
        lastDebounceTime = millis();
    }

    // Check whether the reading has remained stable
    if (millis() - lastDebounceTime >= debounceDelay)
    {
        if (reading != stableButtonState)
        {
            stableButtonState = reading;

            // Count only a confirmed button press
            if (stableButtonState == LOW)
            {
                pressCounter++;

                Serial.print("Button Press Count: ");
                Serial.println(pressCounter);
            }
        }
    }

    lastButtonReading = reading;
}
