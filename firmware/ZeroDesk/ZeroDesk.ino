// ZeroDesk v1.0 - open-source DAW control surface (Arduino Uno)
// MIT License. Sends raw MIDI over serial at 115200 baud (use Hairless MIDI).
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const uint8_t POT_PINS[4] = {A0, A1, A2, A3};
const uint8_t BTN_PINS[3] = {2, 3, 4};          // Play, Stop, Record
const uint8_t FADER_CC[4] = {20, 21, 22, 23};
const uint8_t BTN_CC[3]   = {115, 116, 117};
const uint8_t SAMPLES = 8, DEADBAND = 2;
const unsigned long DEBOUNCE_MS = 15, FRAME_MS = 100;

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
bool oledOk = false;

uint16_t history[4][SAMPLES];
uint16_t total[4];
uint8_t sampleIndex = 0;
int16_t sent[4] = {-1, -1, -1, -1};

bool pressed[3] = {false, false, false};
unsigned long changedAt[3] = {0, 0, 0};
const char *transport = "STOP";
unsigned long lastFrame = 0;

void sendCC(uint8_t cc, uint8_t value) {
  Serial.write(0xB0);                           // Control Change, channel 1
  Serial.write(cc);
  Serial.write(value);
}

void readFaders() {
  for (uint8_t i = 0; i < 4; i++) {
    total[i] -= history[i][sampleIndex];
    history[i][sampleIndex] = analogRead(POT_PINS[i]);
    total[i] += history[i][sampleIndex];
    int16_t value = (total[i] / SAMPLES) >> 3;  // 0-1023 to 0-127
    bool atEnd = (value == 0 || value == 127) && value != sent[i];
    if (atEnd || abs(value - sent[i]) >= DEADBAND) {
      sent[i] = value;
      sendCC(FADER_CC[i], value);
    }
  }
  sampleIndex = (sampleIndex + 1) % SAMPLES;
}

void readButtons() {
  for (uint8_t i = 0; i < 3; i++) {
    bool now = digitalRead(BTN_PINS[i]) == LOW;
    if (now != pressed[i] && millis() - changedAt[i] >= DEBOUNCE_MS) {
      pressed[i] = now;
      changedAt[i] = millis();
      sendCC(BTN_CC[i], now ? 127 : 0);
      if (now) transport = (i == 0) ? "PLAY" : (i == 1) ? "STOP" : "REC";
    }
  }
}

void drawMixer() {
  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.print(F("ZeroDesk  "));
  oled.print(transport);
  for (uint8_t i = 0; i < 4; i++) {
    uint8_t x = 8 + i * 32;
    uint8_t h = map(sent[i], 0, 127, 0, 40);
    oled.drawRect(x, 12, 14, 42, SSD1306_WHITE);
    oled.fillRect(x + 1, 53 - h, 12, h, SSD1306_WHITE);
    oled.setCursor(x + 4, 56);
    oled.print(i + 1);
  }
  oled.display();
}

void setup() {
  Serial.begin(115200);
  for (uint8_t i = 0; i < 3; i++) pinMode(BTN_PINS[i], INPUT_PULLUP);
  for (uint8_t i = 0; i < 4; i++) {
    uint16_t first = analogRead(POT_PINS[i]);
    for (uint8_t s = 0; s < SAMPLES; s++) history[i][s] = first;
    total[i] = first * SAMPLES;
  }
  oledOk = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  if (oledOk) oled.setTextColor(SSD1306_WHITE);
}

void loop() {
  readFaders();
  readButtons();
  if (oledOk && millis() - lastFrame >= FRAME_MS) {
    lastFrame = millis();
    drawMixer();
  }
}
