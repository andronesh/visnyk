// leder

#include <SoftwareSerial.h>
SoftwareSerial serialPhone(3, 2); // TX, RX
const int ledPins[] = {9, 8, 7};
int activeLedIndex = 0;
int direction = LOW;
int directionLedState = LOW;
int ledDelay = 3;
int ledIter = 0;
bool wasUnpressed = true;

void setup() {
    pinMode(9, OUTPUT);
    pinMode(8, OUTPUT);
    pinMode(7, OUTPUT);

    Serial.begin(9600);
    serialPhone.begin(9600);
}

void loop() {
    Serial.println("new loop");
	if (serialPhone.available()) {
		int letter = serialPhone.read();
		Serial.print("Received new direction: ");
		Serial.println(letter);

	    if (direction != letter) {
	        direction = letter;
	    }
	}

    if (ledIter == ledDelay) {
        ledIter = 0;
        digitalWrite(ledPins[activeLedIndex], LOW);

        if (direction == HIGH) {
            activeLedIndex = activeLedIndex + 1;
            if (activeLedIndex == 3) {
                activeLedIndex = 0;
            }
        } else {
            activeLedIndex = activeLedIndex - 1;
            if (activeLedIndex < 0) {
                activeLedIndex = 2;
            }
        }
        digitalWrite(ledPins[activeLedIndex], HIGH);
    } else {
        ledIter = ledIter + 1;
    }
    delay(333);
}