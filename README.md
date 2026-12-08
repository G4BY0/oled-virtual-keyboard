<h1 align="center">OLED Virtual Keyboard</h1>

<p align="center">
  <b>A button-driven on-screen keyboard for 128×64 OLED displays.</b><br>
  Type text on Arduino, ESP32, ESP8266, STM32 and RP2040 projects that have no touchscreen and no serial console.
</p>

<p align="center">
  <a href="https://github.com/G4BY0/oled-virtual-keyboard/actions/workflows/ci.yml"><img src="https://github.com/G4BY0/oled-virtual-keyboard/actions/workflows/ci.yml/badge.svg" alt="CI"></a>
  <a href="https://github.com/G4BY0/oled-virtual-keyboard/releases"><img src="https://img.shields.io/github/v/release/G4BY0/oled-virtual-keyboard?include_prereleases" alt="Latest release"></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/G4BY0/oled-virtual-keyboard" alt="License: Apache-2.0"></a>
</p>

<p align="center">
  <img src="extras/demo.gif" alt="Virtual keyboard running on a 128x64 OLED in the Wokwi simulator" width="720">
</p>

Wi-Fi passwords, device names, short messages: let the user type them right on the device. The keyboard is drawn on the display and controlled with six inputs (up, down, left, right, enter and back) that you read however you want: push buttons, a joystick, a rotary encoder, an I/O expander...

## Features

- Lowercase, uppercase, numbers and symbols layouts.
- Works with the Adafruit OLED drivers (`Adafruit_SSD1306`, `Adafruit_SH1106G`) and any display class with the same methods.
- Input-agnostic: each key is a function that returns `true` while it is pressed.
- Debounce and auto-repeat delay configurable per key.
- Optional maximum length, with a live character counter and a `FULL` indicator.
- Long texts scroll, showing the end of the text with a `...` prefix.
- One call to use it: `String text = keyboard.run();`

## Installation

### Arduino IDE

Open the Library Manager (**Tools → Manage Libraries...**), search for **oled-virtual-keyboard** and click **Install**. When the IDE asks about dependencies, choose **Install all** to get the Adafruit display drivers used by the examples.

To install it manually, download the ZIP from the [releases page](https://github.com/G4BY0/oled-virtual-keyboard/releases) and use **Sketch → Include Library → Add .ZIP Library...**

### PlatformIO

Add the library and your display driver to `platformio.ini`:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
lib_deps =
    https://github.com/G4BY0/oled-virtual-keyboard.git
    adafruit/Adafruit SSD1306
```

## Quick start

Six push buttons wired between the pins and GND, and an SSD1306 on the I2C bus of an Arduino UNO or Nano:

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <VirtualKeyboard.hpp>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

// One function per key: it must return true while the key is pressed
bool readUp()    { return digitalRead(7) == LOW; }
bool readDown()  { return digitalRead(6) == LOW; }
bool readLeft()  { return digitalRead(5) == LOW; }
bool readRight() { return digitalRead(4) == LOW; }
bool readEnter() { return digitalRead(3) == LOW; }
bool readBack()  { return digitalRead(2) == LOW; }

Key up   (Key::UP,    readUp);
Key down (Key::DOWN,  readDown);
Key left (Key::LEFT,  readLeft);
Key right(Key::RIGHT, readRight);
Key enter(Key::ENTER, readEnter);
Key back (Key::BACK,  readBack);

KeyBoard keys(up, down, left, right, enter, back);

// Display, keys, drawing colour and maximum length (0 = no limit)
VirtualKeyboard<Adafruit_SSD1306> keyboard(display, keys, SSD1306_WHITE, 20);

void setup() {
  Serial.begin(115200);
  for (uint8_t pin = 2; pin <= 7; pin++) {
    pinMode(pin, INPUT_PULLUP);
  }
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
}

void loop() {
  String text = keyboard.run();  // Blocks until the user selects "snd" or presses BACK

  if (keyboard.isCancelled()) {
    Serial.println("Cancelled");
  } else {
    Serial.println("You typed: " + text);
  }
}
```

The [examples](examples) are complete sketches with safe default pins for UNO, Nano, Mega, Leonardo, ESP32 (classic, C3, S3), ESP8266, STM32 Blue Pill, Raspberry Pi Pico and Seeed XIAO boards.

## Using the keyboard

| Input | Action |
|---|---|
| Up / Down / Left / Right | Move the selection box. It wraps around the edges. |
| Enter | Type the selected character, or run the selected option. |
| Back | Cancel: `run()` returns an empty `String` and `isCancelled()` returns `true`. |

The column on the right has the special options:

| Option | Action |
|---|---|
| `snd` | Finish and return the text. |
| `ext` | Switch between letters and numbers & symbols. |
| `cap` | Switch between lowercase and uppercase. |
| `del` | Delete the last character. |

The last key of the bottom letters row (after `z`) is the space bar. The numbers & symbols layout has `1`–`9`, `0` and `# & % + - = / * . , ? ! ' : ; ( )`.

## API

### `Key`

```cpp
Key(Key::Type type, Key::ReadFunc read, unsigned long delayUs = 200000);
```

| Parameter | Description |
|---|---|
| `type` | Role of the key: `Key::UP`, `Key::DOWN`, `Key::LEFT`, `Key::RIGHT`, `Key::ENTER` or `Key::BACK`. |
| `read` | `bool function()` that returns `true` while the key is pressed. Plain functions and lambdas without captures work. |
| `delayUs` | Minimum time between two accepted presses, in microseconds. It works as debounce and as auto-repeat rate while the key is held. |

Other methods: `bool push()`, `Key::Type getType()`, `void setDelay(unsigned long us)`, `unsigned long getDelayMicroSeconds()` and `unsigned long getDelayMilliSeconds()`.

### `KeyBoard`

```cpp
KeyBoard(Key& up, Key& down, Key& left, Key& right, Key& enter, Key& back);
```

Groups the six keys. The `Key` objects must stay alive while the keyboard is used (declare them as globals, like in the examples).

### `VirtualKeyboard<DisplayType>`

```cpp
VirtualKeyboard(DisplayType& display, KeyBoard& keys, uint16_t colour, size_t maxCharacters = 30);
```

| Member | Description |
|---|---|
| `String run()` | Shows the keyboard and waits until the user selects `snd` or presses Back. Returns the text, or an empty `String` if it was cancelled. Every call starts with an empty text. |
| `bool isCancelled() const` | `true` if the last `run()` was cancelled with Back, or if there was not enough RAM for `maxCharacters`. |

`maxCharacters` limits the length of the text. Use `0` for no limit (the text can then grow until the RAM runs out).

`DisplayType` must provide the methods of the Adafruit OLED drivers: `clearDisplay()`, `display()`, `setCursor()`, `setTextSize()`, `setTextColor()`, `print()` / `println()`, `drawLine()` and `drawRect()`.

## Notes

- **Display size.** The layout is designed for 128×64 pixel displays with the default 6×8 font.
- **Blocking call.** `run()` doesn't return until the user finishes, so the rest of your `loop()` waits. It calls `yield()` while waiting, so the ESP8266 and ESP32 background tasks keep running.
- **Memory.** The text is stored in an Arduino `String`. On boards with 2 KB of RAM (UNO, Nano) the 128×64 frame buffer already takes 1 KB, so keep `maxCharacters` small.
- **Name clashes.** Everything is in the `ovk` namespace, imported by default with `using namespace ovk;`. If another library also defines `Key` (for example the Keypad library), add `#define OVK_NO_USING_NAMESPACE` before `#include <VirtualKeyboard.hpp>` and write `ovk::Key`, `ovk::KeyBoard` and `ovk::VirtualKeyboard`.

## Tested hardware

| Board | SSD1306 | SH1106G |
|---|:---:|:---:|
| Arduino UNO | ⚠️ low RAM | ⚠️ low RAM |
| Arduino Mega 2560 | ✅ | ✅ |
| ESP32 (NodeMCU) | ✅ | ✅ |
| ESP8266 (NodeMCU) | ✅ | ✅ |
| STM32F103 Blue Pill | ✅ | ✅ |

The UNO runs out of RAM easily: the frame buffer plus a long text don't fit. Use a small `maxCharacters` or a board with more memory.

## Roadmap

- Optional fixed-size buffer instead of `String`.
- Non-blocking API, to keep `loop()` running while the keyboard is open.
- Configurable layouts and support for other display sizes.

## Contributing

Bug reports, ideas and pull requests are welcome in the [issues](https://github.com/G4BY0/oled-virtual-keyboard/issues). Every push is checked with Arduino Lint and the examples are compiled for AVR, ESP32 and ESP8266. See the [changelog](CHANGELOG.md) for the history of changes.

## Credits

Based on a simplified and adapted part of [mebowfen_arduino_creations](https://github.com/mebowfen/mebowfen_arduino_creations) by **mebowfen**. Only the button-controlled virtual keyboard logic was used, restructured into a reusable library. All credit to the original author for the idea and the first implementation.

## License

Released under the [Apache License 2.0](LICENSE).
