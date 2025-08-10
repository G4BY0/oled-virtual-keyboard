<h1 align="center">🧰 Virtual Keyboard for OLED Displays</h1>

<p align="center">
  <b>A button-navigated virtual keyboard for Adafruit-compatible OLED displays.</b><br>
  <i>Ideal for embedded systems without touchscreen or serial input.</i>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/platform-Arduino-blue" alt="Platform Badge"/>
  <img src="https://img.shields.io/github/license/G4BY0/oled-virtual-keyboard" alt="License Badge"/>
  <img src="https://img.shields.io/github/v/release/G4BY0/oled-virtual-keyboard?include_prereleases" alt="Version Badge"/>
  <img src="https://img.shields.io/github/issues/G4BY0/oled-virtual-keyboard" alt="Open Issues"/>
</p>

---

<p align="center">
  <img src="demo/demo.gif" alt="Virtual Keyboard Demo" width="800"/>
</p>

---


## 🎛️ Button Configuration / Custom Input Handling

This virtual keyboard is designed so you can control navigation and selection **via user-defined functions** that return `true` when the corresponding button is pressed.

In other words, **physical buttons are just one example implementation**: you can define these functions to read input from physical buttons, joysticks, pads, or any other digital input method.

For example, in the included example, each button is tied to a function like this:

```cpp
bool read_button_UP()   { return !digitalRead(PIN::BUTTON::UP); }
bool read_button_DOWN() { return !digitalRead(PIN::BUTTON::DOWN); }
bool read_button_LEFT() { return !digitalRead(PIN::BUTTON::LEFT); }
bool read_button_RIGHT(){ return !digitalRead(PIN::BUTTON::RIGHT); }
bool read_button_ENTER(){ return !digitalRead(PIN::BUTTON::ENTER); }
bool read_button_BACK() { return !digitalRead(PIN::BUTTON::BACK); }
```

These functions are then used to create `Key` objects that handle button logic and debounce:

```cpp
Key up    (Key::UP,     read_button_UP,     DEBOUNCE_TIME);
Key down  (Key::DOWN,   read_button_DOWN,   DEBOUNCE_TIME);
Key left  (Key::LEFT,   read_button_LEFT,   DEBOUNCE_TIME);
Key right (Key::RIGHT,  read_button_RIGHT,  DEBOUNCE_TIME);
Key enter (Key::ENTER,  read_button_ENTER,  DEBOUNCE_TIME);
Key back  (Key::BACK,   read_button_BACK,   DEBOUNCE_TIME);
```


## 🔧 Features

- Full light virtual keyboard rendered on OLED
- Navigation and selection buttons are **fully configurable by the user** via custom functions  
- Physical buttons are used in examples, but you can adapt input handling to joysticks, pads, or any digital input  
- Debounce logic is integrated and customizable per button
- Back button is only used for cancel writing
- OLED display support via Adafruit GFX (SSD1306, SH110X, etc.)
- Works with Arduino `String` or (planned) stack-based buffer
- Examples included for fast integration

---

## ⚠️ Memory & Buffer Strategy

This library currently supports two memory handling modes:

| Mode                  | Description                                                                 |
|-----------------------|-----------------------------------------------------------------------------|
| `Arduino String`      | Default mode. Simple to use, but unbounded. May overflow RAM on small MCUs. |
| **Stack buffer (planned)** | Safer memory control via fixed-size buffer. *Not yet implemented.*             |

> ❗ On boards like **Arduino Uno**, using `String` may lead to fragmentation or crashes when RAM is low.

---

## ✅ Platform Compatibility already tested 

| Display               | Board             | Compatible |
|-----------------------|-------------------|------------|
| Adafruit SSD1306      | Arduino Uno       | ⚠️ no*     |
|                       | Arduino Mega      | ✅ Yes     |
|                       | NodeMCU ESP32     | ✅ Yes     |
|                       | NodeMCU ESP8266   | ✅ Yes     |
|                       | Bluepill STM32    | ✅ Yes     |
| Adafruit SH1106G      | Arduino Uno       | ⚠️ no*     |
|                       | Arduino Mega      | ✅ Yes     |
|                       | NodeMCU ESP32     | ✅ Yes     |
|                       | NodeMCU ESP8266   | ✅ Yes     |
|                       | Bluepill STM32    | ✅ Yes     |



> \* Limited by RAM when using `String`. Buffer overflow may occur if excessive input is entered without setting a `MAXIMUM_CHARACTERS` parameter of `VirtualKeyboard` Class.

---

## 🧪 Examples

See the `examples/` directory for working demos on supported boards.

---



## 🤝 Contributions

Feel free to contribute with suggestions, improvements, or bug fixes via pull requests or issues.

---


## 🧩 Based on

This library is based on a simplified and adapted portion of the project [mebowfen_arduino_creations](https://github.com/mebowfen/mebowfen_arduino_creations) by **mebowfen**.

Only the button-controlled virtual keyboard logic was used and restructured.  

All credit to the original author for the idea and initial implementation.

---

## 📄 License

Apache 2.0