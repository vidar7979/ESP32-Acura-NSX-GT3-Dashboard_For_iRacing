
# Hardware Specification

**Project:** ESP32 Acura NSX GT3 Dashboard  
**Version:** v3.0.0  
**Author:** Vidar Gudmundsson  

## 1. Introduction

This document describes the hardware architecture,
components and electrical requirements of the
ESP32 Acura NSX GT3 racing dashboard.

## 2. System Architecture

The system consists of three main hardware sections:

- ESP32 microcontroller
- ILI9341 TFT display
- MCP23017 external RPM LED controller

The ESP32 controls the display through SPI
and the MCP23017 through I2C.

## 3. Bill of Materials (BOM)

| Ref. | Component | Specification | Qty. |
|---|---|---|---:|
| U1 | ESP32 display board | ESP32-32E, 2.8 inch | 1 |
| U2 | GPIO expander | MCP23017 DIP-28 | 1 |
| D1-D4 | Green LED | 5 mm | 4 |
| D5-D12 | Red LED | 5 mm | 8 |
| D13-D16 | Blue LED | 5 mm | 4 |
| R1-R16 | Resistor | 330 Ohm | 16 |
| C1 | Ceramic capacitor | 100 nF | 1 |
| C2 | Electrolytic capacitor | 10 uF | 1 |
| U3 | I2C level shifter | 3.3 V / 5 V | 1 |
| PSU1 | Power supply | Regulated 5 V DC | 1 |

The BOM includes recommended components that
have not yet been confirmed as installed.

## 4. ESP32 Microcontroller

| Parameter | Specification |
|---|---|
| Module | ESP32-32E |
| Architecture | 32-bit Xtensa LX6 |
| Processor | Dual-core |
| Maximum clock | 240 MHz |
| GPIO logic voltage | 3.3 V |
| Board supply voltage | 5 V DC |
| Wi-Fi | 2.4 GHz |
| Bluetooth | Supported |

## 5. TFT Display

| Parameter | Specification |
|---|---|
| Display size | 2.8 inch |
| Display controller | ILI9341 |
| Native resolution | 240 x 320 pixels |
| Operating orientation | Landscape |
| Operating resolution | 320 x 240 pixels |
| Communication | SPI |
| SPI frequency | 10 MHz |
| Backlight control | GPIO21 |
| Software library | Adafruit ILI9341 |

## 6. MCP23017 GPIO Expander

| Parameter | Specification |
|---|---|
| Manufacturer | Microchip Technology |
| Component | MCP23017 |
| Package | DIP-28 |
| GPIO ports | 2 x 8-bit |
| Total GPIO outputs | 16 |
| Communication | I2C |
| I2C address | 0x20 |
| I2C frequency | 100 kHz |
| Supply voltage | 5 V DC |

## 7. RPM LED Configuration

The RPM indicator consists of 16 external LEDs.

| LED | Colour | MCP23017 output |
|---|---|---|
| D1 | Green | GPA0 |
| D2 | Green | GPA1 |
| D3 | Green | GPA2 |
| D4 | Green | GPA3 |
| D5 | Red | GPA4 |
| D6 | Red | GPA5 |
| D7 | Red | GPA6 |
| D8 | Red | GPA7 |
| D9 | Red | GPB0 |
| D10 | Red | GPB1 |
| D11 | Red | GPB2 |
| D12 | Red | GPB3 |
| D13 | Blue | GPB4 |
| D14 | Blue | GPB5 |
| D15 | Blue | GPB6 |
| D16 | Blue | GPB7 |

Each LED has an individual 330 Ohm
current-limiting resistor.

The LEDs are configured as active HIGH
with a common ground.

## 8. Power Supply

The system operates from a regulated 5 V DC supply.

The ESP32 board contains its own voltage
regulator for the 3.3 V logic circuitry.

The prototype uses the 5 V and GND connections
from the ESP32 board UART connector to supply
the MCP23017.

The available current from this connector
must be verified before continuous operation.

## 9. LED Current Measurement

The combined current of all 16 LEDs was
measured using an external 5 V bench supply.

| Parameter | Value |
|---|---|
| Test voltage | 5 V DC |
| Number of LEDs | 16 |
| Total measured current | 88 mA |
| Average current per LED | 5.5 mA |
| Current-limiting resistor | 330 Ohm |

The measurement was performed independently
of the MCP23017.

The actual MCP23017 output current and
voltage drop require further verification.

## 10. Electrical Requirements

- Common ground between all components.
- Individual current-limiting resistors.
- Appropriate I2C voltage level shifting.
- 100 nF supply decoupling capacitor.
- Additional 10 uF supply capacitor.
- Verification of GPIO output current.
- External LED drivers where necessary.

Direct connection of 5 V I2C signals to
ESP32 GPIO pins is not recommended.

## 11. Hardware Validation

| Test | Status |
|---|---|
| ESP32 startup | PASS |
| Display backlight | PASS |
| SPI communication | PASS |
| ILI9341 display | PASS |
| I2C communication | PASS |
| MCP23017 detection | PASS |
| Individual LED operation | PASS |
| RPM LED simulation | PASS |
| Combined display and LEDs | PASS |
| LED bench current measurement | PASS |
| MCP23017 electrical load | Pending |
| I2C voltage level verification | Pending |
| Long-term operation | Pending |

## 12. Future Hardware Development

- Custom printed circuit board (PCB)
- Dedicated LED driver circuit
- Custom dashboard enclosure
- Adjustable LED brightness
- Improved power distribution
- USB telemetry interface
- Wireless telemetry interface
