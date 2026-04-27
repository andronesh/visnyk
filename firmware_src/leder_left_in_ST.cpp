// leder

#include <SoftwareSerial.h>
SoftwareSerial serialPhone(3, 2); // TX, RX

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <U8g2_for_Adafruit_GFX.h>

#define TFT_RST    A1
#define TFT_DC     A2
#define TFT_CS     A3
#define OLED_WIDTH 160
#define OLED_HEIGHT 80
Adafruit_ST7735 screen = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);
U8G2_FOR_ADAFRUIT_GFX u8g2;
// Adafruit_ST7735 oled(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);

const int PIN_LED_BLU = 10;
const int PIN_LED_GRN = 9;
const int PIN_LED_YLW = 8;
const int PIN_LED_RED = 7;

const int PIN_BUZZER = 6;

const int PIN_BTN_START = 12;

bool wasUnpressedStart = true;

char activeLed = 'n';

int playMusic = 0;
bool notePlaying = false;
int currentNoteIndex = 0;
int currentNoteDuration = 0;
unsigned long noteStartTime = 0;

const int melodyLength = 8;

const int infoMelody[] = { 622, 659, 622, 659, 622, 659, 622, 659 };
const int infoDurations[] = { 150, 150, 150, 150, 150, 150, 150, 300 };

const int successMelody[] = { 262, 262, 392, 392, 440, 440, 392, 0 };
const int successDurations[] = { 200, 200, 200, 200, 200, 200, 400, 0 };

const int warnMelody[] = { 880, 830, 784, 740, 698, 659, 622, 588 };
const int warnDurations[] = { 100, 100, 100, 100, 100, 100, 100, 300 };

const int errorMelody[] = { 988, 622, 466, 220, 466, 220, 466, 220 };
const int errorDurations[] = { 100, 150, 200, 500, 200, 500, 200, 500 };

void setup() {
    screen.initR(INITR_MINI160x80);
    delay(500);                   // Optional delay to stabilize
    screen.setRotation(3);
    screen.fillScreen(ST77XX_BLACK);
    screen.invertDisplay(true);

    // screen.setTextSize(3);
    // screen.setCursor(10, 10);
    // screen.println("It works!");

    u8g2.begin(screen);  // Link U8G2 to Adafruit display
    u8g2.setFont(u8g2_font_inr24_t_cyrillic );  // Use a Cyrillic font
    u8g2.setForegroundColor(ST77XX_WHITE); // Text color
    u8g2.setCursor(8, 55);
    u8g2.print("KABOOM");

    pinMode(PIN_BTN_START, INPUT_PULLUP);

    pinMode(PIN_LED_GRN, OUTPUT);
    pinMode(PIN_LED_YLW, OUTPUT);
    pinMode(PIN_LED_RED, OUTPUT);

    pinMode(PIN_LED_RED, OUTPUT);

    Serial.begin(9600);
    serialPhone.begin(9600);
}

void loop() {
    int startBtnState = digitalRead(PIN_BTN_START);
    if (startBtnState == LOW) {
        if (wasUnpressedStart) {
            Serial.println("START button is pressed");
            serialPhone.print('S');
            wasUnpressedStart = false;
        }
    } else {
        wasUnpressedStart = true;
    }
    if (playMusic) {
        switch(playMusic) {
            case 1:
                playMelodyNote(infoMelody, infoDurations);
                break;
            case 2:
                playMelodyNote(successMelody, successDurations);
                break;
            case 3:
                playMelodyNote(warnMelody, warnDurations);
                break;
            case 4:
                playMelodyNote(errorMelody, errorDurations);
                break;
            default:
                break;
        }


    }
    if (serialPhone.available()) {
        char letter = serialPhone.read();
        Serial.print("Received new LED: ");
        Serial.println(letter);

        if (activeLed != letter) {
            activeLed = letter;
            switch (letter) {
                case 'b':
                    digitalWrite(PIN_LED_BLU, LOW);
                    screen.fillScreen(ST77XX_BLACK);
                    break;
                case 'B':
                    noxAll();
                    digitalWrite(PIN_LED_BLU, HIGH);
                    // startMusic(1);
                    displayText("ВКЛЮЧАЙ");
                    break;
                case 'g':
                    digitalWrite(PIN_LED_GRN, LOW);
                    screen.fillScreen(ST77XX_BLACK);
                    break;
                case 'G':
                    noxAll();
                    digitalWrite(PIN_LED_GRN, HIGH);
                    startMusic(2);
                    displayText("ВИНОСЬ");
                    break;
                case 'y':
                    digitalWrite(PIN_LED_YLW, LOW);
                    screen.fillScreen(ST77XX_BLACK);
                    break;
                case 'Y':
                    noxAll();
                    digitalWrite(PIN_LED_YLW, HIGH);
                    startMusic(3);
                    displayText("ЖИВЛЕННЯ");
                    break;
                case 'r':
                    digitalWrite(PIN_LED_RED, LOW);
                    screen.fillScreen(ST77XX_BLACK);
                    break;
                case 'R':
                    noxAll();
                    digitalWrite(PIN_LED_RED, HIGH);
                    startMusic(4);
                    displayText("МІНЯЙ ДРОН");
                    break;
                default:
                    noxAll();
                    break;
            }
        }
    }
    delay(33);
}

void displayText(String text) {
    screen.fillScreen(ST77XX_BLACK);
    u8g2.setCursor(8, 55);
    u8g2.print(text);
}

void startMusic(int melodyId) {
    playMusic = melodyId;
    currentNoteIndex = 0;
    currentNoteDuration = 0;
}

void playMelodyNote(int melody[], int durations[]) {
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

void noxAll() {
    digitalWrite(PIN_LED_BLU, LOW);
    digitalWrite(PIN_LED_GRN, LOW);
    digitalWrite(PIN_LED_YLW, LOW);
    digitalWrite(PIN_LED_RED, LOW);
}