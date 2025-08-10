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


## 🔧 Features

- Full virtual QWERTY-like keyboard rendered on OLED
- Navigation using physical buttons (up/down/left/right/select/back)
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



> \* Limited by RAM when using `String`. Buffer overflow may occur if excessive input is entered.

---

## 🧪 Examples

See the `examples/` directory for working demos on supported boards.

---



## 🎥 Demo

You can include a GIF or `.mp4` preview here to demonstrate how the keyboard works in action.

```bash
📂 docs/demo.gif

```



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