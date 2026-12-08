/*
  ExampleWithSSD1306 - oled-virtual-keyboard

  Type text on a 128x64 SSD1306 OLED with six push buttons and print it
  to the Serial Monitor (115200 baud).

  Wiring
    OLED (I2C)  VCC -> 3V3 or 5V, GND -> GND, SDA/SCL -> the board's I2C pins
    Buttons     one leg to the pin listed below, the other leg to GND
                (internal pull-ups are used, so a pressed button reads LOW)

  Controls
    UP / DOWN / LEFT / RIGHT   move the selection box
    ENTER                      type the selected character or run the selected option
    BACK                       cancel: run() returns an empty String
    snd = send   ext = numbers & symbols   cap = uppercase   del = delete

  https://github.com/G4BY0/oled-virtual-keyboard
*/

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <VirtualKeyboard.hpp>

// ---------------------------------------------------------------------------
// Display
// ---------------------------------------------------------------------------
#define SCREEN_WIDTH  128   // OLED width, in pixels
#define SCREEN_HEIGHT 64    // OLED height, in pixels
#define OLED_RESET    -1    // Reset pin, or -1 if the module shares the board's reset
#define OLED_ADDRESS  0x3C  // Most modules use 0x3C. Try 0x3D if the screen stays blank

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ---------------------------------------------------------------------------
// Button pins: safe defaults for common boards. Change them to match your wiring.
// Order: UP, DOWN, LEFT, RIGHT, ENTER, BACK
// ---------------------------------------------------------------------------
#if defined(ARDUINO_AVR_LEONARDO) || defined(ARDUINO_AVR_MICRO) || defined(ARDUINO_AVR_PROMICRO)
  // Pins 2 and 3 are the I2C pins on these boards
  const uint8_t PIN_UP = 7, PIN_DOWN = 6, PIN_LEFT = 5, PIN_RIGHT = 4, PIN_ENTER = 9, PIN_BACK = 8;

#elif defined(ARDUINO_XIAO_ESP32C3)
  // D0, D1, D2, D3, D10, D9 (GPIO 2 and 9 are boot pins: don't hold those buttons while resetting)
  const uint8_t PIN_UP = 2, PIN_DOWN = 3, PIN_LEFT = 4, PIN_RIGHT = 5, PIN_ENTER = 10, PIN_BACK = 9;

#elif defined(CONFIG_IDF_TARGET_ESP32)
  // Classic ESP32 (ESP32 DevKit, NodeMCU-32S...). Default I2C: SDA 21, SCL 22
  const uint8_t PIN_UP = 32, PIN_DOWN = 33, PIN_LEFT = 25, PIN_RIGHT = 26, PIN_ENTER = 27, PIN_BACK = 14;

#elif defined(CONFIG_IDF_TARGET_ESP32C3)
  // ESP32-C3 dev boards. Default I2C: SDA 8, SCL 9
  const uint8_t PIN_UP = 0, PIN_DOWN = 1, PIN_LEFT = 3, PIN_RIGHT = 4, PIN_ENTER = 5, PIN_BACK = 10;

#elif defined(ARDUINO_ARCH_ESP32)
  // ESP32-S2 / S3 / C6... Check your board's pinout. Default I2C on S2/S3: SDA 8, SCL 9
  const uint8_t PIN_UP = 4, PIN_DOWN = 5, PIN_LEFT = 6, PIN_RIGHT = 7, PIN_ENTER = 15, PIN_BACK = 16;

#elif defined(ESP8266)
  // NodeMCU / Wemos D1 mini: D5, D6, D7, D3, D4, D0. I2C: D2 (SDA), D1 (SCL)
  // D3 and D4 are boot pins: don't hold those buttons while resetting.
  // D0 (GPIO16) has no internal pull-up: add a 10k resistor from D0 to 3V3.
  const uint8_t PIN_UP = 14, PIN_DOWN = 12, PIN_LEFT = 13, PIN_RIGHT = 0, PIN_ENTER = 2, PIN_BACK = 16;

#elif defined(STM32F1xx) || defined(__STM32F1__)
  // STM32F103 "Blue Pill". I2C1: SDA PB7, SCL PB6
  const uint8_t PIN_UP = PA0, PIN_DOWN = PA1, PIN_LEFT = PA2, PIN_RIGHT = PA3, PIN_ENTER = PA4, PIN_BACK = PA5;

#elif defined(ARDUINO_ARCH_RP2040)
  // Raspberry Pi Pico: GP10 to GP15 (free on both RP2040 cores)
  const uint8_t PIN_UP = 10, PIN_DOWN = 11, PIN_LEFT = 12, PIN_RIGHT = 13, PIN_ENTER = 14, PIN_BACK = 15;

#elif defined(ARDUINO_SEEED_XIAO_M0) || defined(SEEED_XIAO_M0)
  // Seeed XIAO SAMD21 (D4 and D5 are the I2C pins)
  const uint8_t PIN_UP = 0, PIN_DOWN = 1, PIN_LEFT = 2, PIN_RIGHT = 3, PIN_ENTER = 8, PIN_BACK = 9;

#else
  // Arduino UNO, Nano, Mega, UNO R4, Teensy and most other boards
  const uint8_t PIN_UP = 7, PIN_DOWN = 6, PIN_LEFT = 5, PIN_RIGHT = 4, PIN_ENTER = 3, PIN_BACK = 2;
#endif

// ---------------------------------------------------------------------------
// Keys: one read function per key. It must return true while the key is pressed.
// You can read anything here: buttons, a joystick, a rotary encoder, an I/O expander...
// ---------------------------------------------------------------------------
bool readUp()    { return digitalRead(PIN_UP)    == LOW; }
bool readDown()  { return digitalRead(PIN_DOWN)  == LOW; }
bool readLeft()  { return digitalRead(PIN_LEFT)  == LOW; }
bool readRight() { return digitalRead(PIN_RIGHT) == LOW; }
bool readEnter() { return digitalRead(PIN_ENTER) == LOW; }
bool readBack()  { return digitalRead(PIN_BACK)  == LOW; }

// Minimum time between two accepted presses, in microseconds.
// Works as debounce and as auto-repeat rate while a key is held. Each key can use its own value.
const unsigned long KEY_DELAY_US = 250000UL;  // 250 ms

Key up   (Key::UP,    readUp,    KEY_DELAY_US);
Key down (Key::DOWN,  readDown,  KEY_DELAY_US);
Key left (Key::LEFT,  readLeft,  KEY_DELAY_US);
Key right(Key::RIGHT, readRight, KEY_DELAY_US);
Key enter(Key::ENTER, readEnter, KEY_DELAY_US);
Key back (Key::BACK,  readBack,  KEY_DELAY_US);

KeyBoard keys(up, down, left, right, enter, back);

// Maximum number of characters the user can type (0 = no limit)
const size_t MAX_TEXT_LENGTH = 50;

VirtualKeyboard<Adafruit_SSD1306> keyboard(display, keys, SSD1306_WHITE, MAX_TEXT_LENGTH);

void setup() {

  Serial.begin(115200);
  while (!Serial && millis() < 3000) {  // Boards with native USB: wait up to 3 s for the Serial Monitor
    delay(10);
  }

  const uint8_t buttonPins[] = { PIN_UP, PIN_DOWN, PIN_LEFT, PIN_RIGHT, PIN_ENTER, PIN_BACK };
  for (uint8_t pin : buttonPins) {
    pinMode(pin, INPUT_PULLUP);
  }

  // ESP32 / ESP8266 with custom I2C pins: call Wire.begin(SDA_PIN, SCL_PIN) here.
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println(F("SSD1306 not found. Check the wiring and the I2C address."));
    for (;;) {
      delay(1000);  // Don't proceed
    }
  }
}

void loop() {

  // Shows the keyboard and waits until the user selects "snd" or presses BACK
  String text = keyboard.run();

  if (keyboard.isCancelled()) {
    Serial.println(F("Cancelled"));
  } else {
    Serial.print(F("Text: "));
    Serial.println(text);
  }
}
