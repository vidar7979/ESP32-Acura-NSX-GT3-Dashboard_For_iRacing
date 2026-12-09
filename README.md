# ESP32 Acura NSX GT3 Dashboard

![Version](https://img.shields.io/badge/Version-v3.0.0-blue)
![Platform](https://img.shields.io/badge/Platform-ESP32-orange)
![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)
![Status](https://img.shields.io/badge/Status-In_Development-yellow)


## Dashboard Preview

![Acura NSX GT3 Dashboard](images/Dashboard_Reference.webp)

*Acura NSX GT3 inspired dashboard design with
16 external RPM shift LEDs.*


## 1. Introduction

This project is an ESP32-based racing dashboard
inspired by the Bosch DDU 10 motorsport display
used in the Acura NSX GT3 EVO 22.

The project is designed for sim racing, with
future integration of live iRacing telemetry.

## 2. Features

- Acura NSX GT3 dashboard layout
- 320 x 240 landscape display
- Large central gear indicator
- Graphical RPM indicator
- 16 external RPM shift LEDs
- Tyre pressure indicators
- Vehicle speed
- Fuel remaining
- Fuel consumption per lap
- Traction Control System (TCS)
- Anti-lock Braking System (ABS)
- Predicted lap time
- Lap gain and loss
- TC Cut indicator
- Simulated gear changes
- Non-blocking timing using millis()
- Partial display updates

## 3. Hardware


### ESP32 Display Board

| Front View | Rear View |
|---|---|
| ![Front](images/ESP32_Board_Front.jpg) | ![Rear](images/ESP32_Board_Back.jpg) |
| Microcontroller | ESP32-32E |
| Display | 2.8-inch TFT LCD |
| Display driver | ILI9341 |
| Resolution | 240 x 320 pixels |
| GPIO expander | MCP23017 |
| Green LEDs | 4 x 5 mm |
| Red LEDs | 8 x 5 mm |
| Blue LEDs | 4 x 5 mm |
| LED resistors | 16 x 330 Ohm |
| Supply voltage | 5 V DC |
| I2C level shifter | 3.3 V / 5 V |

## 4. GPIO Configuration

### 4.1 ILI9341 Display

| Function | ESP32 GPIO |
|---|---|
| MOSI | GPIO13 |
| MISO | GPIO12 |
| SCLK | GPIO14 |
| CS | GPIO15 |
| DC | GPIO2 |
| Backlight | GPIO21 |
| RESET | ESP32 EN |

### 4.2 MCP23017

| Function | Configuration |
|---|---|
| SDA | GPIO23 |
| SCL | GPIO18 |
| I2C address | 0x20 |
| I2C frequency | 100 kHz |

### 4.3 RPM LEDs

| MCP23017 output | LED colour |
|---|---|
| GPA0 - GPA3 | Green |
| GPA4 - GPA7 | Red |
| GPB0 - GPB3 | Red |
| GPB4 - GPB7 | Blue |

Use appropriate I2C voltage level shifting
between the ESP32 and a 5 V MCP23017.

Verify the LED current and use external LED
drivers where necessary.

## 5. Software Requirements

- Arduino IDE 2.3.11
- ESP32 board package by Espressif Systems
- Adafruit GFX Library
- Adafruit ILI9341
- Adafruit BusIO
- Wire library
- SPI library

## 6. Installation

1. Download or clone this repository.
2. Open the Arduino sketch in Arduino IDE.
3. Install the required libraries.
4. Select the appropriate ESP32 board.
5. Select the correct COM port.
6. Verify and compile the source code.
7. Upload the program to the ESP32.
8. Open Serial Monitor at 115200 baud.

## 7. Development Status

| Function | Status |
|---|---|
| ESP32 communication | Tested |
| ILI9341 display | Tested |
| MCP23017 communication | Tested |
| External RPM LEDs | Tested |
| Combined dashboard and LEDs | Tested |
| Acura dashboard v3.0.0 | Pending validation |
| Electrical load verification | Pending |
| Live iRacing telemetry | Planned |

## 8. Version History

| Version | Description |
|---|---|
| v1.0.0 | Initial dashboard and LED tests |
| v1.1.0 | Combined display and LED test |
| v2.0.0 | Dashboard with lap timing |
| v3.0.0 | Acura NSX GT3 dashboard layout |

## 9. Future Development

- Live iRacing telemetry
- USB serial communication
- Wireless telemetry communication
- Vehicle-specific RPM limits
- Configurable shift lights
- Multiple racing dashboard layouts
- PCB design
- Custom dashboard enclosure

## 10. Author

Vidar Gudmundsson

## 11. Disclaimer

This is an independent sim racing project.

It is not affiliated with Acura, Honda,
Bosch Motorsport or iRacing.

The current version uses simulated vehicle data
and is intended for development and testing.
