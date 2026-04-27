// buttoner

#include <SoftwareSerial.h>
SoftwareSerial serialPhone(6, 5); // TX, RX

int direction = LOW;
int directionLedState = LOW;
int longPressLedState = LOW;
bool wasUnpressed = true;
int pressTime = 0;


void setup() {
    pinMode(3, INPUT_PULLUP);
    pinMode(9, OUTPUT);
    pinMode(2, OUTPUT);
    Serial.begin(9600);
    serialPhone.begin(9600);
}

void loop() {
    int directionButtonState = digitalRead(3);
    if (directionButtonState == LOW) {
        Serial.print("button pressed, direction was ");
        Serial.println(direction);
        if (wasUnpressed) {
            direction = !direction;
            serialPhone.print(direction);
            Serial.print("--- new direction was sent: ");
            Serial.println(direction);
            wasUnpressed = false;
        } else {
            pressTime = pressTime + 1;
        }
        Serial.print("    now is ");
        Serial.print(direction);
        Serial.print(", pressed for ");
        Serial.println(pressTime);
    } else {
        if (pressTime > 8) {
            longPressLedState = !longPressLedState;
            digitalWrite(9, longPressLedState);
        }
        wasUnpressed = true;
        pressTime = 0;
    }
    if (directionLedState != direction) {
        digitalWrite(2, direction);
        directionLedState = direction;
    }
    delay(50);
}