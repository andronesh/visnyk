// buttoner

#include <Arduino.h>
#include <SoftwareSerial.h>
#include <pitches.h>

SoftwareSerial serialPhone(3, 2); // TX, RX

bool wasUnpressedRst = true;
bool wasUnpressedBlu = true;
bool wasUnpressedGrn = true;
bool wasUnpressedYlw = true;
bool wasUnpressedRed = true;

const int PIN_BUZZER = 5;

const int PIN_START_LED = 4;
const int PIN_RED_LED   = 9;
const int PIN_GREEN_LED = 10;
const int PIN_BLUE_LED  = 11;

char activeLed = 'n';

const int PIN_RESET_BTN  = 0;
const int PIN_BLUE_BTN  = 12;
const int PIN_GRN_BTN   = 8;
const int PIN_YLW_BTN   = 7;
const int PIN_RED_BTN   = 6;

const int loopDelay = 25;

int playMusic = 0;
bool notePlaying = false;
int currentNoteIndex = 0;
int currentNoteDuration = 0;
unsigned long noteStartTime = 0;

// const int melody[] = {
//     NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, REST,
//     NOTE_A4, NOTE_B4, NOTE_C5, NOTE_C5, REST,
//     NOTE_C5, NOTE_D5, NOTE_B4, NOTE_B4, REST,
//     NOTE_A4, NOTE_G4, NOTE_A4, REST,
    
//     NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, REST,
//     NOTE_A4, NOTE_B4, NOTE_C5, NOTE_C5, REST,
//     NOTE_C5, NOTE_D5, NOTE_B4, NOTE_B4, REST,
//     NOTE_A4, NOTE_G4, NOTE_A4, REST,
    
//     NOTE_E4, NOTE_G4, NOTE_A4, NOTE_A4, REST,
//     NOTE_A4, NOTE_C5, NOTE_D5, NOTE_D5, REST,
//     NOTE_D5, NOTE_E5, NOTE_F5, NOTE_F5, REST,
//     NOTE_E5, NOTE_D5, NOTE_E5, NOTE_A4, REST,
    
//     NOTE_A4, NOTE_B4, NOTE_C5, NOTE_C5, REST,
//     NOTE_D5, NOTE_E5, NOTE_A4, REST,
//     NOTE_A4, NOTE_C5, NOTE_B4, NOTE_B4, REST,
//     NOTE_C5, NOTE_A4, NOTE_B4, REST
// };

// const int durations[] = {
//     90, 90, 180, 90, 90,
//     90, 90, 180, 90, 90,
//     90, 90, 180, 90, 90,
//     90, 90, 180, 90,
    
//     90, 90, 180, 90, 90,
//     90, 90, 180, 90, 90,
//     90, 90, 180, 90, 90,
//     90, 90, 180, 90,
    
//     90, 90, 180, 90, 90,
//     90, 90, 180, 90, 90,
//     90, 90, 180, 90, 90,
//     90, 90, 90, 180, 90,
    
//     90, 90, 180, 90, 90,
//     180, 90, 180, 90,
//     90, 90, 180, 90, 90,
//     90, 90, 180, 180
// };

int melody[] = {
  NOTE_A4, 0, NOTE_A4, 0, NOTE_A4, 0, NOTE_F4, NOTE_C5, NOTE_A4, 0, NOTE_F4, NOTE_C5, NOTE_A4, 0, NOTE_E5, 0, NOTE_E5, 0, NOTE_E5, 0, NOTE_F5, NOTE_C5, NOTE_GS4, NOTE_F4, NOTE_C5, NOTE_A4, 0
};

int durations[] = {
  250, 250, 250, 250, 250, 250, 200, 150, 250, 250, 200, 150, 375, 250,
  250, 250, 250, 250, 250, 200, 150, 250, 250, 200, 150, 375, 250
};

const int melodyLength = sizeof(melody) / sizeof(melody[0]);

void setup() {
    pinMode(PIN_BUZZER, OUTPUT);
    
    pinMode(PIN_RESET_BTN, INPUT_PULLUP);
    pinMode(PIN_BLUE_BTN, INPUT_PULLUP);
    pinMode(PIN_GRN_BTN, INPUT_PULLUP);
    pinMode(PIN_YLW_BTN, INPUT_PULLUP);
    pinMode(PIN_RED_BTN, INPUT_PULLUP);

    pinMode(PIN_START_LED, OUTPUT);
    pinMode(PIN_RED_LED, OUTPUT);
    pinMode(PIN_GREEN_LED, OUTPUT);
    pinMode(PIN_BLUE_LED, OUTPUT);

    lightNone();

    Serial.begin(9600);
    serialPhone.begin(9600);
}

void loop() {
    if (serialPhone.available()) {
        char command = serialPhone.read();
        if (command == 'S') {
            digitalWrite(PIN_START_LED, HIGH);
            startMusic();
        }
    }
    if (playMusic) {
         unsigned long currentTime = millis();

        if (!notePlaying && currentNoteIndex < melodyLength) {
            tone(PIN_BUZZER, melody[currentNoteIndex]);
            noteStartTime = currentTime;
            notePlaying = true;
        }

        if (notePlaying && (currentTime - noteStartTime >= durations[currentNoteIndex])) {
            noTone(PIN_BUZZER);
            currentNoteIndex++;
            notePlaying = false;
        }

        if (currentNoteIndex == melodyLength) {
            playMusic = 0;
        }
    }

    int rstBtnState = digitalRead(PIN_RESET_BTN);
    if (rstBtnState == HIGH) {
        if (wasUnpressedRst) {
            Serial.println(rstBtnState);
            digitalWrite(PIN_START_LED, LOW);
            playMusic = 0;
            noTone(PIN_BUZZER);
            if (activeLed >= 'A' && activeLed <= 'Z') {
                activeLed += 32;
            }
            lightNone();
            serialPhone.print(activeLed);
            wasUnpressedRst = false;
        }
    } else {
        wasUnpressedRst = true;
    }

    int bluBtnState = digitalRead(PIN_BLUE_BTN);
    if (bluBtnState == LOW) {
        if (wasUnpressedBlu) {
            Serial.println("BLUE button is pressed");
            if (activeLed == 'B') {
                activeLed = 'b';
                lightNone();
            } else {
                activeLed = 'B';
                lightBlue();
            }
            serialPhone.print(activeLed);
            Serial.println(activeLed);
            wasUnpressedBlu = false;
        }
    } else {
        wasUnpressedBlu = true;
    }

    int grnBtnState = digitalRead(PIN_GRN_BTN);
    if (grnBtnState == LOW) {
        if (wasUnpressedGrn) {
            Serial.println("GREEN button is pressed");
            if (activeLed == 'G') {
                activeLed = 'g';
                lightNone();
            } else {
                activeLed = 'G';
                lightGreen();
            }
            serialPhone.print(activeLed);
            Serial.println(activeLed);
            wasUnpressedGrn = false;
        }
    } else {
        wasUnpressedGrn = true;
    }

    int ylwBtnState = digitalRead(PIN_YLW_BTN);
    if (ylwBtnState == LOW) {
        if (wasUnpressedYlw) {
            Serial.println("YELLOW button is pressed");
            if (activeLed == 'Y') {
                activeLed = 'y';
                lightNone();
            } else {
                activeLed = 'Y';
                lightYellow();
            }
            serialPhone.print(activeLed);
            Serial.println(activeLed);
            wasUnpressedYlw = false;
        }
    } else {
        wasUnpressedYlw = true;
    }


    int redBtnState = digitalRead(PIN_RED_BTN);
    if (redBtnState == LOW) {
        if (wasUnpressedRed) {
            Serial.println("RED button is pressed");
            if (activeLed == 'R') {
                activeLed = 'r';
                lightNone();
            } else {
                activeLed = 'R';
                lightRed();
            }
            serialPhone.print(activeLed);
            Serial.println(activeLed);
            wasUnpressedRed = false;
        }
    } else {
        wasUnpressedRed = true;
    }

        delay(loopDelay);
}

void startMusic() {
    playMusic = true;
    currentNoteIndex = 0;
    currentNoteDuration = 0;
}

void lightNone() {
    analogWrite(PIN_RED_LED, 0);
    analogWrite(PIN_GREEN_LED, 0);
    analogWrite(PIN_BLUE_LED, 0);
}

void lightBlue() {
    analogWrite(PIN_RED_LED, 0);
    analogWrite(PIN_GREEN_LED, 0);
    analogWrite(PIN_BLUE_LED, 255);
}

void lightGreen() {
    analogWrite(PIN_RED_LED, 0);
    analogWrite(PIN_GREEN_LED, 255);
    analogWrite(PIN_BLUE_LED, 0);
}

void lightYellow() {
    analogWrite(PIN_RED_LED, 255);
    analogWrite(PIN_GREEN_LED, 107);
    analogWrite(PIN_BLUE_LED, 0);
}

void lightRed() {
    analogWrite(PIN_RED_LED, 255);
    analogWrite(PIN_GREEN_LED, 0);
    analogWrite(PIN_BLUE_LED, 0);
}