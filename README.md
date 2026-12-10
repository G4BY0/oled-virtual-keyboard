<p align="center">
  <img src="extras/banner.svg" alt="OLED Virtual Keyboard: an on-screen keyboard for 128×64 OLED displays" width="100%">
</p>

<p align="center">
  <a href="https://github.com/G4BY0/oled-virtual-keyboard/actions/workflows/ci.yml"><img src="https://github.com/G4BY0/oled-virtual-keyboard/actions/workflows/ci.yml/badge.svg" alt="CI status"></a>
  <a href="https://www.ardu-badge.com/oled-virtual-keyboard"><img src="https://www.ardu-badge.com/badge/oled-virtual-keyboard.svg" alt="Arduino Library Manager version"></a>
  <a href="https://registry.platformio.org/libraries/g4by0/oled-virtual-keyboard"><img src="https://badges.registry.platformio.org/packages/g4by0/library/oled-virtual-keyboard.svg" alt="PlatformIO Registry version"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-Apache%202.0-3fb950" alt="License: Apache 2.0"></a>
</p>

<p align="center">
  <a href="#features">Features</a> ·
  <a href="#compatibility">Compatibility</a> ·
  <a href="#installation">Installation</a> ·
  <a href="#quick-start">Quick start</a> ·
  <a href="#wiring">Wiring</a> ·
  <a href="#using-the-keyboard">Usage</a> ·
  <a href="#api-reference">API</a> ·
  <a href="#examples">Examples</a> ·
  <a href="#troubleshooting">Troubleshooting</a>
</p>

---

**OLED Virtual Keyboard** lets the people using your device type text (Wi-Fi credentials, names, labels, short messages) right on a 128×64 OLED display. There's no need for a touchscreen or a serial console: the keyboard is drawn on the screen and driven by six inputs (up, down, left, right, enter and back) that you read however you want.

<p align="center">
  <img src="extras/demo.gif" alt="Typing with the virtual keyboard in the Wokwi simulator" width="720">
  <br>
  <sub>Running in the <a href="https://wokwi.com">Wokwi</a> simulator with an SSD1306 display and six push buttons.</sub>
</p>

## Features

- **Three layouts:** lowercase, uppercase, and numbers & symbols, plus space and delete.
- **Any input device:** each key is a function that returns `true` while it's pressed. Use push buttons, a joystick, a rotary encoder, an I/O expander...
- **Debounce and auto-repeat** configurable per key.
- **Length limit** with a live character counter and a `FULL` indicator.
- **Scrolling text box** for texts longer than the screen.
- **Works with any OLED driver** that has the methods of the [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) and [Adafruit SH110X](https://github.com/adafruit/Adafruit_SH110X) drivers.
- **One call to use it:** `String text = keyboard.run();`

## Compatibility

| Display | Driver library | Class |
|---|---|---|
| SSD1306 128×64 (0.96") | [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) | `Adafruit_SSD1306` |
| SH1106 128×64 (1.3") | [Adafruit SH110X](https://github.com/adafruit/Adafruit_SH110X) | `Adafruit_SH1106G` |

| Board | Tested on hardware | Compiled in CI |
|---|:---:|:---:|
| Arduino UNO | ⚠️ low RAM | ✅ |
| Arduino Mega 2560 | ✅ | ✅ |
| Arduino Leonardo | | ✅ |
| ESP32 | ✅ | ✅ |
| ESP8266 (NodeMCU) | ✅ | ✅ |
| STM32F103 Blue Pill | ✅ | |

The library doesn't depend on the architecture, so other boards supported by the Adafruit drivers (RP2040, SAMD, Teensy...) should work too.

## Installation

### Arduino IDE

1. Open **Sketch → Include Library → Manage Libraries...** (<kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>I</kbd>).
2. Search for **oled-virtual-keyboard** and click **Install**.
3. When the IDE asks about dependencies, choose **Install all** to get the Adafruit display drivers used by the examples.

To install a specific version by hand, download its ZIP from the [releases](https://github.com/G4BY0/oled-virtual-keyboard/releases) page and use **Sketch → Include Library → Add .ZIP Library...**

### PlatformIO

The library is in the [PlatformIO Registry](https://registry.platformio.org/libraries/g4by0/oled-virtual-keyboard). Add it to `platformio.ini` together with your display driver:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
lib_deps =
    g4by0/oled-virtual-keyboard@^0.2.0
    adafruit/Adafruit SSD1306
```

You can also search for it in **PIO Home → Libraries**. To use the latest code from GitHub instead of a release, replace the first line of `lib_deps` with `https://github.com/G4BY0/oled-virtual-keyboard.git`.

## Quick start

Six push buttons and an SSD1306 display on an Arduino UNO or Nano (see [Wiring](#wiring)):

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

Upload it, open the Serial Monitor at 115200 baud and type something on the display.

## Wiring

Each button goes between a pin and GND: the sketches enable the internal pull-ups, so a pressed button reads `LOW`. The display goes to the board's I2C pins and to 3V3 or 5V (most modules accept both; check yours).

| Signal | UNO / Nano | Mega 2560 | ESP32 DevKit | ESP8266 NodeMCU |
|---|:---:|:---:|:---:|:---:|
| UP | D7 | D7 | GPIO 32 | D5 |
| DOWN | D6 | D6 | GPIO 33 | D6 |
| LEFT | D5 | D5 | GPIO 25 | D7 |
| RIGHT | D4 | D4 | GPIO 26 | D3 |
| ENTER | D3 | D3 | GPIO 27 | D4 |
| BACK | D2 | D2 | GPIO 14 | D0 ¹ |
| OLED SDA | A4 | D20 | GPIO 21 | D2 |
| OLED SCL | A5 | D21 | GPIO 22 | D1 |

¹ D0 (GPIO16) has no internal pull-up: add a 10 kΩ resistor from D0 to 3V3.

These are the pins used by the [examples](#examples), which also have pin maps for the Leonardo, ESP32-C3, ESP32-S3, STM32 Blue Pill, Raspberry Pi Pico and Seeed XIAO boards.

## Using the keyboard

<p align="center">
  <img src="extras/screen-layout.svg" alt="Screen layout: text box, character counter, keys, special options and selection box" width="820">
</p>

| Input | Action |
|---|---|
| <kbd>UP</kbd> <kbd>DOWN</kbd> <kbd>LEFT</kbd> <kbd>RIGHT</kbd> | Move the selection box. It wraps around the edges. |
| <kbd>ENTER</kbd> | Type the selected character, or run the selected option. |
| <kbd>BACK</kbd> | Cancel: `run()` returns an empty `String` and `isCancelled()` returns `true`. |

| Option | Action |
|---|---|
| `snd` | Finish and return the text. |
| `ext` | Switch between letters and numbers & symbols. |
| `cap` | Switch between lowercase and uppercase. |
| `del` | Delete the last character. |

| Layout | Row 1 | Row 2 | Row 3 |
|---|---|---|---|
| Lowercase | `a b c d e f g h i` | `j k l m n o p q r` | `s t u v w x y z ␣` |
| Uppercase | `A B C D E F G H I` | `J K L M N O P Q R` | `S T U V W X Y Z ␣` |
| Numbers & symbols | `1 2 3 4 5 6 7 8 9` | `0 # & % + - = / *` | `. , ? ! ' : ; ( )` |

`␣` is the space bar, shown as a blank key on the display.

Good to know:

- `run()` blocks until the user finishes, so the rest of `loop()` waits. It calls `yield()` while waiting, so the ESP8266 and ESP32 background tasks (Wi-Fi, watchdog) keep running.
- The layout is designed for 128×64 displays with the default 6×8 font.
- The text is stored in an Arduino `String`. When `maxCharacters` is set, its memory is reserved before the keyboard opens.

## API reference

The API is in three headers: [`VirtualKeyboard.hpp`](src/VirtualKeyboard.hpp), [`KeyBoard.hpp`](src/KeyBoard/KeyBoard.hpp) and [`Key.h`](src/KeyBoard/Key.h). Include `<VirtualKeyboard.hpp>` (or `<oled-virtual-keyboard.h>`, which is the same).

### `Key`

```cpp
Key(Key::Type type, Key::ReadFunc read, unsigned long delayUs = 200000);
```

| Parameter | Description |
|---|---|
| `type` | Role of the key: `Key::UP`, `Key::DOWN`, `Key::LEFT`, `Key::RIGHT`, `Key::ENTER` or `Key::BACK`. |
| `read` | `bool` function that returns `true` while the key is pressed. Plain functions and lambdas without captures work. |
| `delayUs` | Minimum time between two accepted presses, in microseconds. It works as debounce and as auto-repeat rate while the key is held. |

| Method | Description |
|---|---|
| `bool push()` | `true` if the key is pressed and the delay has passed since the last accepted press. |
| `Key::Type getType() const` | Role of the key. |
| `void setDelay(unsigned long us)` | Changes the delay, in microseconds. |
| `unsigned long getDelayMicroSeconds() const` | The delay, in microseconds. |
| `unsigned long getDelayMilliSeconds() const` | The delay, in milliseconds. |

### `KeyBoard`

```cpp
KeyBoard(Key& up, Key& down, Key& left, Key& right, Key& enter, Key& back);
```

Groups the six keys. It keeps references to them, so the `Key` objects must stay alive while the keyboard is used: declare them as globals, as in the examples.

### `VirtualKeyboard<DisplayType>`

```cpp
VirtualKeyboard(DisplayType& display, KeyBoard& keys, uint16_t colour, size_t maxCharacters = 30);
```

| Parameter | Description |
|---|---|
| `display` | The display object, for example an `Adafruit_SSD1306` or an `Adafruit_SH1106G`. |
| `keys` | The six keys. |
| `colour` | Drawing colour: `SSD1306_WHITE` or `SH110X_WHITE`. |
| `maxCharacters` | Maximum length of the text. `0` means no limit (only the free RAM). |

| Method | Description |
|---|---|
| `String run()` | Shows the keyboard and waits until the user selects `snd` or presses BACK. Returns the text, or an empty `String` if it was cancelled. Every call starts with an empty text. |
| `bool isCancelled() const` | `true` if the last `run()` was cancelled with BACK, or if there wasn't enough RAM for `maxCharacters`. |

`DisplayType` can be any class with these methods, which all the Adafruit OLED drivers have: `clearDisplay()`, `display()`, `setCursor()`, `setTextSize()`, `setTextColor()`, `print()` / `println()`, `drawLine()` and `drawRect()`.

### Other input devices

The read functions can use any input. For example, an analog joystick on an Arduino UNO, with its X axis on `A0`, its Y axis on `A1` and its button on pin 2, plus a back button on pin 3:

```cpp
// Thresholds for a 10-bit ADC (0-1023). On an ESP32 (12-bit, 0-4095) use about 1200 and 2900,
// and analog pins that exist on your board, such as GPIO 34 and 35.
bool readLeft()  { return analogRead(A0) < 300; }
bool readRight() { return analogRead(A0) > 700; }
bool readUp()    { return analogRead(A1) < 300; }
bool readDown()  { return analogRead(A1) > 700; }
bool readEnter() { return digitalRead(2) == LOW; }
bool readBack()  { return digitalRead(3) == LOW; }
```

## Examples

| Example | Description |
|---|---|
| [`ExampleWithSSD1306`](examples/ExampleWithSSD1306/ExampleWithSSD1306.ino) | SSD1306 128×64 over I2C and six push buttons. Prints the text to the Serial Monitor. |
| [`ExampleWithSH1106G`](examples/ExampleWithSH1106G/ExampleWithSH1106G.ino) | The same for 1.3" SH1106 modules. |

In the Arduino IDE they're under **File → Examples → oled-virtual-keyboard**. Both include the pin maps listed in [Wiring](#wiring).

## Troubleshooting

<details>
<summary><b>The screen stays blank</b></summary>

Check the wiring and the power. Most modules use the I2C address `0x3C`, but some use `0x3D` (`OLED_ADDRESS` in the examples). 1.3" modules usually have an SH1106 controller: use the SH1106G example.

</details>

<details>
<summary><b>The screen shows noise on one side</b></summary>

The display controller doesn't match the driver: an SH1106 display driven with `Adafruit_SSD1306`, or the other way around. Use the example for your controller.

</details>

<details>
<summary><b>Keys don't respond, or presses happen on their own</b></summary>

Each button must go between the pin and GND, and the pin must use `INPUT_PULLUP`. A floating pin causes random presses. On the ESP8266, D0 (GPIO16) has no internal pull-up: add a 10 kΩ resistor to 3V3.

</details>

<details>
<summary><b>Keys repeat too fast or too slowly</b></summary>

Change the delay of each `Key` (third argument of the constructor, in microseconds) or call `setDelay()`. The default is 200 ms and the examples use 250 ms.

</details>

<details>
<summary><b>The Arduino UNO resets or behaves erratically</b></summary>

The UNO has 2 KB of RAM and the 128×64 frame buffer takes 1 KB of it. Use a small `maxCharacters`, keep your strings in flash with `F()`, or use a board with more RAM (Mega, ESP32...).

</details>

<details>
<summary><b><code>Key</code> is ambiguous or defined twice</b></summary>

Another library also defines `Key`, for example [Keypad](https://github.com/Chris--A/Keypad). Add `#define OVK_NO_USING_NAMESPACE` before `#include <VirtualKeyboard.hpp>` and write `ovk::Key`, `ovk::KeyBoard` and `ovk::VirtualKeyboard`.

</details>

## Roadmap

- [ ] Optional fixed-size buffer instead of `String`
- [ ] Non-blocking API, so `loop()` keeps running while the keyboard is open
- [ ] Custom layouts and other display sizes

## Contributing

Bug reports, ideas and pull requests are welcome. Read the [contributing guide](CONTRIBUTING.md), then [report a bug](https://github.com/G4BY0/oled-virtual-keyboard/issues/new?template=bug_report.yml) or [request a feature](https://github.com/G4BY0/oled-virtual-keyboard/issues/new?template=feature_request.yml). Every push runs Arduino Lint and compiles the examples for AVR, ESP32 and ESP8266, and every release is listed in the [changelog](CHANGELOG.md).

## Credits

- Based on the button-controlled keyboard from [mebowfen_arduino_creations](https://github.com/mebowfen/mebowfen_arduino_creations) by **mebowfen**, restructured into a reusable library. All credit to the original author for the idea and the first implementation.
- Drawing goes through the [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library) based display drivers.
- The demo was recorded in the [Wokwi](https://wokwi.com) simulator.

## License

Released under the [Apache License 2.0](LICENSE).

<p align="center"><sub>Made by <a href="https://github.com/G4BY0">G4BY0</a></sub></p>
