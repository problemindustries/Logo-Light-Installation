// Problem Industries logo on a 16x16 WS2812B matrix driven by ESP32.
// Press IO0 to toggle between static and circular pulse wave animation.

#include <FastLED.h>

#define LED_PIN     15
#define BUTTON_PIN  0
#define WIDTH       16
#define HEIGHT      16
#define NUM_LEDS    (WIDTH * HEIGHT)
#define BRIGHTNESS  90
#define LED_TYPE    WS2812B
#define COLOR_ORDER GRB

CRGB leds[NUM_LEDS];

// Problem Industries mark, 16x16. 1 = lit, 0 = off.
// Derived from problem_industries_mark.svg (400x400, 25px cells).
const uint16_t LOGO[HEIGHT] = {
  0b0100100101100000, // row 0
  0b1001001011110000, // row 1
  0b0010010011110000, // row 2
  0b0100100101100000, // row 3
  0b1001001000000110, // row 4
  0b0010010000001111, // row 5
  0b0100100100001111, // row 6
  0b1001001000000110, // row 7
  0b0110000011001100, // row 8
  0b1111000010001000, // row 9
  0b1111000000110011, // row 10
  0b0110000000100010, // row 11
  0b0000011011001100, // row 12
  0b0000111110001000, // row 13
  0b0000111100110011, // row 14
  0b0000011000100010  // row 15
};

enum Mode { MODE_STATIC, MODE_WAVE };
Mode mode = MODE_STATIC;

// Wave config: phase advances slowly, brightness peak sweeps top-left → bottom-right diagonally.
const uint8_t WAVE_SPEED = 1;       // phase units per frame
const uint8_t WAVE_WIDTH = 90;      // falloff sharpness (lower = wider band)
const uint16_t FRAME_MS = 20;       // ~50 fps (was 30 = 33 fps, 50% faster)
uint16_t wavePhase = 0;

// Button debounce
const uint16_t DEBOUNCE_MS = 50;
int lastButtonReading = HIGH;
int buttonState = HIGH;
uint32_t lastDebounceTime = 0;

uint16_t xyToIndex(uint8_t x, uint8_t y) {
  if (y & 1) {
    return y * WIDTH + (WIDTH - 1 - x);
  }
  return y * WIDTH + x;
}

bool logoPixel(uint8_t x, uint8_t y) {
  return LOGO[y] & (1 << (WIDTH - 1 - x));
}

void drawStatic() {
  for (uint8_t y = 0; y < HEIGHT; y++) {
    for (uint8_t x = 0; x < WIDTH; x++) {
      leds[xyToIndex(x, y)] = logoPixel(x, y) ? CRGB(255, 220, 200) : CRGB::Black;
    }
  }
}

// Precomputed radial distance from center (7.5, 7.5) in 0..255 space.
// Max distance ~= sqrt(7.5^2 + 7.5^2) ≈ 10.6. Scale so max maps to 255.
uint8_t radialDist(uint8_t x, uint8_t y) {
  int16_t dx = (int16_t)(x * 2) - 15; // 2x to avoid fractional center
  int16_t dy = (int16_t)(y * 2) - 15;
  uint16_t d2 = (uint16_t)(dx * dx + dy * dy);
  // sqrt via FastLED helper
  uint8_t d = sqrt16(d2); // 0..~21
  // Scale 0..21 → 0..255
  uint16_t scaled = ((uint16_t)d * 255) / 21;
  if (scaled > 255) scaled = 255;
  return (uint8_t)scaled;
}

void drawWave() {
  // Radial: ring of peak brightness expands from center outward, wraps.
  for (uint8_t y = 0; y < HEIGHT; y++) {
    for (uint8_t x = 0; x < WIDTH; x++) {
      uint16_t idx = xyToIndex(x, y);
      if (!logoPixel(x, y)) {
        leds[idx] = CRGB::Black;
        continue;
      }
      uint8_t r = radialDist(x, y);
      int16_t delta = (int16_t)r - (int16_t)(wavePhase & 0xFF);
      if (delta > 128) delta -= 256;
      if (delta < -128) delta += 256;
      int16_t absDelta = delta < 0 ? -delta : delta;
      int16_t bri = 255 - (absDelta * 255) / WAVE_WIDTH;
      if (bri < 8) bri = 8;
      if (bri > 255) bri = 255;
      // Scale warm-white target (255,220,200) by per-pixel brightness.
      leds[idx] = CRGB(
        (uint8_t)((bri * 255) / 255),
        (uint8_t)((bri * 220) / 255),
        (uint8_t)((bri * 200) / 255)
      );
    }
  }
}

void handleButton() {
  int reading = digitalRead(BUTTON_PIN);
  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }
  if ((millis() - lastDebounceTime) > DEBOUNCE_MS) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) { // pressed (active low, internal pull-up)
        mode = (mode == MODE_STATIC) ? MODE_WAVE : MODE_STATIC;
        wavePhase = 0;
      }
    }
  }
  lastButtonReading = reading;
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.clear(true);
  drawStatic();
  FastLED.show();
}

void loop() {
  handleButton();

  static uint32_t lastFrame = 0;
  uint32_t now = millis();
  if (now - lastFrame >= FRAME_MS) {
    lastFrame = now;
    if (mode == MODE_WAVE) {
      drawWave();
      wavePhase += WAVE_SPEED;
      FastLED.show();
    } else {
      // Static: redraw once after mode switch, then idle.
      static Mode lastDrawn = MODE_WAVE;
      if (lastDrawn != MODE_STATIC) {
        drawStatic();
        FastLED.show();
        lastDrawn = MODE_STATIC;
      }
    }
  }
}
