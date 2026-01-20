# Smart Agriculture Firmware (STM32F103)

SmartAgriculture is firmware for an STM32F103ZETx-based controller that collects
sensor data (soil moisture, light, temperature and humidity), displays status on
an OLED, and publishes telemetry via ESP8266 MQTT to Huawei Cloud IoTDA. It also
toggles fan, light, and water outputs for actuator testing.

## Features
- ADC sampling for soil moisture and light sensors
- DHT11 temperature and humidity input
- I2C OLED status display
- ESP8266 AT command integration for Wi-Fi and MQTT
- UART logging on USART2
- GPIO outputs for fan, light, and water pump

## Hardware
- MCU: STM32F103ZETx
- Wi-Fi: ESP8266 (USART1, 115200)
- Display: 0.96 inch OLED via I2C1
- Sensors:
  - Soil moisture: ADC1
  - Light: ADC2
  - DHT11: PA3
- Actuators:
  - Fan: PB11
  - Light: PB10
  - Water pump: PB12

## Repository Layout
- `Core/` application source and headers
- `Drivers/` STM32 HAL and CMSIS
- `SmartAgriculture.ioc` STM32CubeMX project
- `CMakeLists.txt` CMake build for arm-none-eabi

## Build
Prerequisites:
- arm-none-eabi-gcc toolchain
- CMake 3.30 or newer
- Ninja or Make (optional)

Build (out-of-tree):
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Artifacts are generated in `build/` (ELF, BIN, HEX).

## Flash
Use your preferred tool (STM32CubeProgrammer, ST-Link, OpenOCD) and a board
config that matches STM32F103ZETx. Example with OpenOCD:

```sh
openocd -f <your-board>.cfg -c "program build/SmartAgriculture.elf verify reset exit"
```

## Configuration
Wi-Fi credentials and MQTT settings are defined as AT command macros in
`Core/Src/main.c`. Update these values before building:

- SSID and password (`CWJAP`)
- MQTT client ID, username, password
- Huawei Cloud IoTDA endpoint and topics

## Usage
- Power on the board and connect ESP8266 and OLED.
- The firmware samples sensors and publishes telemetry on a fixed interval.
- UART logs are available on USART2 (115200).

## Contributing
Issues and pull requests are welcome. Please keep changes focused and use clear
English commit messages.

## License
MIT License. See `LICENSE`.
