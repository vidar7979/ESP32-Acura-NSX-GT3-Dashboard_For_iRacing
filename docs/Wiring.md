
# Wiring and GPIO Configuration

**Project:** ESP32 Acura NSX GT3 Dashboard  
**Version:** v3.0.0  
**Author:** Vidar Gudmundsson  

## 1. Introduction

This document describes the electrical connections
and GPIO configuration of the racing dashboard.

For component specifications, refer to
[Hardware Specification](Hardware.md).

## 2. System Block Diagram

```mermaid
flowchart TD
    PC[PC / iRacing - Future Integration]
    ESP[ESP32-32E]
    TFT[ILI9341 TFT Display]
    LS[I2C Level Shifter]
    MCP[MCP23017]
    G[4 Green LEDs]
    R[8 Red LEDs]
    B[4 Blue LEDs]

    PC -.-> ESP
    ESP -->|SPI| TFT
    ESP -->|I2C 3.3V| LS
    LS -->|I2C 5V| MCP
    MCP --> G
    MCP --> R
    MCP --> B
```

## 3. ESP32 GPIO Configuration

| GPIO | Function | Interface |
|---|---|---|
| GPIO2 | TFT DC | SPI |
| GPIO12 | TFT MISO | SPI |
| GPIO13 | TFT MOSI | SPI |
| GPIO14 | TFT SCLK | SPI |
| GPIO15 | TFT CS | SPI |
| GPIO18 | MCP23017 SCL | I2C |
| GPIO21 | TFT Backlight | Digital output |
| GPIO23 | MCP23017 SDA | I2C |

## 4. ILI9341 Display Connections

The TFT display is integrated into the ESP32 board.

| Display signal | ESP32 connection |
|---|---|
| MOSI | GPIO13 |
| MISO | GPIO12 |
| SCLK | GPIO14 |
| CS | GPIO15 |
| DC | GPIO2 |
| RESET | Shared board reset |
| Backlight | GPIO21 |

### 4.1 SPI Configuration

| Parameter | Value |
|---|---|
| SPI bus | HSPI |
| Clock frequency | 10 MHz |
| Display rotation | 1 |
| Display width | 320 pixels |
| Display height | 240 pixels |

## 5. MCP23017 Pin Configuration

The MCP23017 is a 16-bit GPIO expander
in a DIP-28 package.

| Pin | Name | Connection |
|---:|---|---|
| 1 | GPB0 | Red LED 9 |
| 2 | GPB1 | Red LED 10 |
| 3 | GPB2 | Red LED 11 |
| 4 | GPB3 | Red LED 12 |
| 5 | GPB4 | Blue LED 13 |
| 6 | GPB5 | Blue LED 14 |
| 7 | GPB6 | Blue LED 15 |
| 8 | GPB7 | Blue LED 16 |
| 9 | VDD | +5 V |
| 10 | VSS | GND |
| 11 | NC | Not connected |
| 12 | SCL | GPIO18 via level shifter |
| 13 | SDA | GPIO23 via level shifter |
| 14 | NC | Not connected |
| 15 | A0 | GND |
| 16 | A1 | GND |
| 17 | A2 | GND |
| 18 | RESET | +5 V |
| 19 | INTA | Not connected |
| 20 | INTB | Not connected |
| 21 | GPA0 | Green LED 1 |
| 22 | GPA1 | Green LED 2 |
| 23 | GPA2 | Green LED 3 |
| 24 | GPA3 | Green LED 4 |
| 25 | GPA4 | Red LED 5 |
| 26 | GPA5 | Red LED 6 |
| 27 | GPA6 | Red LED 7 |
| 28 | GPA7 | Red LED 8 |

## 6. I2C Configuration

| Parameter | Value |
|---|---|
| SDA | GPIO23 |
| SCL | GPIO18 |
| Clock frequency | 100 kHz |
| MCP23017 address | 0x20 |
| ESP32 logic voltage | 3.3 V |
| MCP23017 supply voltage | 5 V |

### 6.1 Address Configuration

| Address pin | Logic level |
|---|---|
| A0 | LOW |
| A1 | LOW |
| A2 | LOW |

The resulting 7-bit I2C address is 0x20.

### 6.2 Voltage Level Shifting

A bidirectional I2C level shifter is required
between the 3.3 V ESP32 and the 5 V MCP23017.

| Level shifter pin | Connection |
|---|---|
| LV | 3.3 V |
| HV | 5 V |
| GND | Common ground |
| LV1 | ESP32 GPIO23 |
| HV1 | MCP23017 SDA |
| LV2 | ESP32 GPIO18 |
| HV2 | MCP23017 SCL |

Ensure suitable I2C pull-up resistors are
provided on both voltage sides.

## 7. RPM LED Connections

Each LED has an individual 330 Ohm resistor.

Prototype connection:

```text
MCP23017 GPIO
      |
    330R
      |
   LED Anode
      |
   LED Cathode
      |
     GND
```

The LEDs operate with active HIGH logic.

| GPIO state | LED state |
|---|---|
| LOW | OFF |
| HIGH | ON |

Direct LED drive is subject to verification
of MCP23017 output current and package limits.

## 8. Physical LED Arrangement

```text
LED 01 - 04 : GREEN
LED 05 - 12 : RED
LED 13 - 16 : BLUE

 G G G G R R R R R R R R B B B B
```

The LEDs illuminate progressively as
engine RPM increases.

## 9. Power Supply Connections

| Connection | Voltage |
|---|---|
| ESP32 board supply | 5 V DC |
| ESP32 logic supply | 3.3 V DC |
| MCP23017 VDD | 5 V DC |
| MCP23017 VSS | GND |
| Level shifter LV | 3.3 V DC |
| Level shifter HV | 5 V DC |

All components must share a common ground.

## 10. Supply Decoupling

Recommended capacitors:

| Capacitor | Value | Connection |
|---|---|---|
| C1 | 100 nF | MCP23017 VDD to GND |
| C2 | 10 uF | 5 V to GND |

Place C1 as close as possible to the
MCP23017 power supply pins.

## 11. Electrical Verification

Before continuous operation, verify:

- Correct supply voltage.
- Common ground connections.
- Correct LED polarity.
- Individual LED current.
- Combined MCP23017 output current.
- Available current from the 5 V supply.
- Correct I2C voltage levels.
- Correct I2C pull-up resistors.
- Stable operation with all LEDs illuminated.

## 12. References

- [Hardware Specification](Hardware.md)
- [Project README](../README.md)
- [MCP23017 - Microchip](https://www.microchip.com/en-us/product/MCP23017)
