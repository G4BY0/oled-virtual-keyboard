# Contributing

Thanks for helping to improve oled-virtual-keyboard!

## Reporting bugs

Open a [bug report](https://github.com/G4BY0/oled-virtual-keyboard/issues/new?template=bug_report.yml) and include:

- the board and the version of its Arduino core,
- the display module and its controller (SSD1306 or SH1106),
- the version of this library,
- the smallest sketch that shows the problem, what you expected and what happened instead.

Ideas and improvements go in a [feature request](https://github.com/G4BY0/oled-virtual-keyboard/issues/new?template=feature_request.yml).

## Pull requests

- The library uses the Arduino 1.5 layout: the sources are in `src/`, the examples in `examples/` and everything else (images, docs) in `extras/`.
- Everything lives in the `ovk` namespace. Internal helpers go in `ovk::detail`.
- The library must not print to `Serial`. While it waits for the user it calls `yield()`, so the ESP8266 and ESP32 background tasks keep running.
- Keep it light for AVR boards: avoid `double`, 64-bit types and big buffers.
- Compile both examples on at least one AVR board and one ESP32 or ESP8266 board before opening the pull request.

Every push and pull request runs the [CI workflow](.github/workflows/ci.yml): Arduino Lint, a version check and the examples compiled for the UNO, Mega, Leonardo, ESP32 and ESP8266.

## Releasing a new version

1. Update the version in all these places (the CI fails if they don't match):
   - `version` in `library.properties` and `library.json`,
   - the PlatformIO `lib_deps` example (`g4by0/oled-virtual-keyboard@^X.Y.Z`) in `README.md`,
   - `PROJECT_NUMBER` in `Doxyfile`,
   - a new `## [X.Y.Z]` section in `CHANGELOG.md`.
2. Merge into `main`, create the tag `vX.Y.Z` and publish a GitHub release with the changelog notes.
3. The Arduino Library Manager picks up the new tag automatically, usually within a day, and the PlatformIO Registry imports it from there. The version badges in the README update by themselves.
4. If the PlatformIO Registry doesn't get the new version, publish it by hand with `pio pkg publish` from the repository folder.
