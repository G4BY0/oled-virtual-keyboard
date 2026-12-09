# Changelog

All notable changes to this project are documented in this file.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/) and the project uses [Semantic Versioning](https://semver.org/).

## [0.2.0] - 2026-12-08

First release prepared for the Arduino Library Manager and the PlatformIO Registry.

### Fixed
- The library now uses the standard `src/` layout. Before, the Arduino IDE did not compile `KeyBoard/*.cpp` and sketches failed to link (`undefined reference to Key::Key(...)`). Only PlatformIO built it.
- Include path `Keyboard/KeyBoard.hpp` had the wrong case and failed on Linux and macOS.
- `run()` waited for keys in a busy loop without `yield()`, which can trigger the watchdog on ESP8266. It now calls `yield()` while waiting.
- The SH1106G example folder and sketch names didn't match, so the Arduino IDE could not open it.
- Examples: they didn't compile on boards without a pin table entry, `FUNCTION_DEFINITION 2` used undefined key names, the I2C pins were initialized with themselves (`SDA = SDA`), and the ESP32/ESP8266 button pins included flash pins (GPIO 6 and 7).
- `isCancelled()` documentation said the opposite of what it returns.
- License metadata: `library.json` said MIT while the project is Apache-2.0, and `LICENSE` now contains the full license text.

### Changed
- Everything is inside the `ovk` namespace, imported by default with `using namespace ovk;`. Define `OVK_NO_USING_NAMESPACE` to turn that off if another library uses the same names (for example `Key`).
- Internal macros (`CANCELLED`, `FINISHED`, `PRESSED`, `MAX_ROWS`, `MAX_COLUMNS`...) were replaced by constants and no longer leak into sketches. Use `if (keyboard.isCancelled())` instead of comparing with `CANCELLED`.
- `Key` and `VirtualKeyboard` use 32-bit types instead of 64-bit and `double` (smaller and faster on AVR). `getDelayMilliSeconds()` and `getDelayMicroSeconds()` return `unsigned long`.
- Debounce is applied once per key (`Key::push()`); `KeyBoard` no longer keeps a second timer.
- The library no longer prints to `Serial`. If there's not enough RAM for the text, `run()` returns an empty `String` and `isCancelled()` returns `true`.
- The demo GIF moved to `extras/`; the legacy ESP-IDF `component.mk` was removed.
- `library.properties` and `library.json` use the same name (`oled-virtual-keyboard`), list the example dependencies and the `Display` category.

### Added
- GitHub Actions workflow that runs Arduino Lint (in `submit` or `update` mode, depending on whether the library is already in the Library Manager), checks that every file uses the same version and compiles the examples for AVR, ESP32 and ESP8266.
- `oled-virtual-keyboard.h`, a header named after the library (same as including `VirtualKeyboard.hpp`).
- README with installation, wiring, usage, API and troubleshooting sections, plus a banner and a screen layout diagram in `extras/`.
- Contributing guide and issue templates for bug reports and feature requests.
- `keywords.txt` for syntax highlighting in the Arduino IDE 1.x.

## [0.1.0] - 2025-08-10

- First version.

[0.2.0]: https://github.com/G4BY0/oled-virtual-keyboard/compare/v0.1.0...v0.2.0
[0.1.0]: https://github.com/G4BY0/oled-virtual-keyboard/releases/tag/v0.1.0
