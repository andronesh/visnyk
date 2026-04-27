#include <Arduino.h>
#include <SoftwareSerial.h>
SoftwareSerial serialPhone(3, 2); // TX, RX

int direction = LOW;
int directionLedState = LOW;
int longPressLedState = LOW;

const int PIN_RED_LED   = 9;
const int PIN_GREEN_LED = 10;
const int PIN_BLUE_LED  = 11;

const int PIN_BLUE_BTN  = 12;
const int PIN_GRN_BTN = 8;
const int PIN_RED_BTN = 6;
const int PIN_YLW_BTN = 7;

bool wasUnpressedBlu = true;
bool wasUnpressedGrn = true;
bool wasUnpressedYlw = true;
bool wasUnpressedRed = true;

void setup() {
    pinMode(PIN_BLUE_BTN, INPUT_PULLUP);
    pinMode(PIN_GRN_BTN, INPUT_PULLUP);
    pinMode(PIN_RED_BTN, INPUT_PULLUP);
    pinMode(PIN_YLW_BTN, INPUT_PULLUP);

    pinMode(PIN_RED_LED, OUTPUT);
    pinMode(PIN_GREEN_LED, OUTPUT);
    pinMode(PIN_BLUE_LED, OUTPUT);
    // Serial.begin(9600);
    serialPhone.begin(9600);
}

void loop() {
    // int blueBtnState = digitalRead(PIN_BLUE_BTN);
    int grnBtnState = digitalRead(PIN_GRN_BTN);
    int ylwBtnState = digitalRead(PIN_RED_BTN);
    int redBtnState = digitalRead(PIN_YLW_BTN);
    if (grnBtnState == LOW) {
        if (wasUnpressedGrn) {
            direction = !direction;
            serialPhone.print(direction);
            wasUnpressedGrn = false;
        }
    } else {
        wasUnpressedGrn = true;
    }
    if (directionLedState != direction) {
        digitalWrite(2, direction);
        directionLedState = direction;
    }
    delay(50);

    analogWrite(PIN_RED_LED, 255);
    analogWrite(PIN_GREEN_LED, 107);
    analogWrite(PIN_BLUE_LED, 0);
}