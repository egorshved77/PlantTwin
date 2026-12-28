# PlantTwin

A Qt 5 desktop dashboard and ESP32 sensor node for monitoring plant health.

| Optimal | Dry soil | Dry air | Overheating | Night |
|---|---|---|---|---|
| ![](resources/optimal.png) | ![](resources/drought.png) | ![](resources/dryair.png) | ![](resources/overheat.png) | ![](resources/night.png) |

An ESP32 samples soil moisture, air temperature, humidity and light. The desktop app parses serial frames, displays trends and changes the plant avatar based on configurable thresholds.

## Build

Use CMake 3.16+, C++17 and Qt 5 with Widgets, SerialPort, Charts and LinguistTools. The firmware uses PlatformIO.

```sh
cmake -S . -B build
cmake --build build
pio run -d esp32_firmware
```

## Serial link

Use 115200 baud. Each newline-terminated frame contains SOIL, TEMP, HUM and LUX fields followed by an XOR checksum. Compare [firmware](esp32_firmware/src/main.cpp) with the [desktop parser](src/serialmanager.cpp) when adding a sensor.
