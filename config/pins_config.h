#ifndef PINS_CONFIG_H
#define PINS_CONFIG_H


/*

 * Raspberry Pi Pico W GPIO Pin Definitions.
 *
 * This section defines the pin mappings for communication peripherals
 * (UART, SPI, I2C) and other components of the kit.
 *
 * Naming Convention: PERIPHERAL_FUNCTION_PIN_SETX
 * - PERIPHERAL: Name of the peripheral (e.g., UART0, SPI1, I2C0).
 * - FUNCTION: The pin's role within the peripheral (e.g., TX, RX, SCK, SDA, CSN).
 * - PIN_SETX: Identifies the specific set of GPIO pins used for that
 * particular peripheral configuration.
 * "Sets" are numbered in ascending order (Set1, Set2, etc.)
 * following the counter-clockwise sequence of the GPIO pins on the board,
 * as per the official Raspberry Pi Pico W documentation.
 *
 * Example: For UART0, Set1 uses GP0/GP1, Set2 uses GP12/GP13, and so on,
 * following the physical pin order on the board.
 *
 * Official Pinout Diagram Reference:
 * - Raspberry Pi Pico and Pico W Pinout Diagram (PDF):
 * https://datasheets.raspberrypi.com/pico/Pico-2-Pinout.pdf
 * (Please note: This link refers to the Pico R3 pinout, which is generally
 * the same for Pico W's GPIOs. Consult the Pico W datasheet for Wi-Fi specifics.)
 *
 * Additional Documentation:
 * - Raspberry Pi Pico W Datasheet
 * - Raspberry Pi Pico W Getting Started Guide
 * - RP2040 Datasheet (for in-depth pin multiplexing details)


RASPBERRY PI PICO W - COMPLETE PINOUT
========================================

┌─────────────────────────────────┐
│                                 │
│          RASPBERRY PI PICO W    │
│                                 │
│                                 │
│            ┌─────────┐          │
│            │ RP2040  │          │
│            │   MCU   │          │
│            └─────────┘          │
│                                 │
│  ┌─────────┐  ┌─────────┐       │
│  │ FLASH   │  │ ANTENNA │       │
│  │  2MB    │  │  WiFi   │       │
│  └─────────┘  └─────────┘       │
└─────────────────────────────────┘

PINS (LEFT SIDE - 1 to 20):
===============================

GP0  ●●─┤1                             40├─●● VBUS (5V USB)
GP1  ●●─┤2                             39├─●● VSYS (2-5V)
GND  ●●─┤3                             38├─●● GND
GP2  ●●─┤4                             37├─●● 3V3_EN
GP3  ●●─┤5                             36├─●● 3V3(OUT)
GP4  ●●─┤6                             35├─●● ADC_VREF
GP5  ●●─┤7                             34├─●● GP28/ADC2
GND  ●●─┤8                             33├─●● GND
GP6  ●●─┤9                             32├─●● GP27/ADC1
GP7  ●●─┤10                            31├─●● GP26/ADC0
GP8  ●●─┤11                            30├─●● RUN
GP9  ●●─┤12                            29├─●● GP22
GND  ●●─┤13                            28├─●● GND
GP10 ●●─┤14                            27├─●● GP21
GP11 ●●─┤15                            26├─●● GP20
GP12 ●●─┤16                            25├─●● GP19
GP13 ●●─┤17                            24├─●● GP18
GND  ●●─┤18                            23├─●● GND
GP14 ●●─┤19                            22├─●● GP17
GP15 ●●─┤20                            21├─●● GP16


GPIO PIN FUNCTIONALITIES (GP0-GP28):
==========================================

GPIO │ PRIMARY FUNCTION      │ ALTERNATIVE FUNCTIONS
─────────────────────────────────────────────────────────
GP0  │ Digital I/O           │ UART0 TX, I2C0 SDA, SPI0 RX
GP1  │ Digital I/O           │ UART0 RX, I2C0 SCL, SPI0 CSn
GP2  │ Digital I/O           │ UART0 CTS, I2C1 SDA, SPI0 SCK
GP3  │ Digital I/O           │ UART0 RTS, I2C1 SCL, SPI0 TX
GP4  │ Digital I/O           │ UART1 TX, I2C0 SDA, SPI0 RX
GP5  │ Digital I/O           │ UART1 RX, I2C0 SCL, SPI0 CSn
GP6  │ Digital I/O           │ UART1 CTS, I2C1 SDA, SPI0 SCK
GP7  │ Digital I/O           │ UART1 RTS, I2C1 SCL, SPI0 TX
GP8  │ Digital I/O           │ UART1 TX, I2C0 SDA, SPI1 RX
GP9  │ Digital I/O           │ UART1 RX, I2C0 SCL, SPI1 CSn
GP10 │ Digital I/O           │ UART1 CTS, I2C1 SDA, SPI1 SCK
GP11 │ Digital I/O           │ UART1 RTS, I2C1 SCL, SPI1 TX
GP12 │ Digital I/O           │ UART0 TX, I2C0 SDA, SPI1 RX
GP13 │ Digital I/O           │ UART0 RX, I2C0 SCL, SPI1 CSn
GP14 │ Digital I/O           │ UART0 CTS, I2C1 SDA, SPI1 SCK
GP15 │ Digital I/O           │ UART0 RTS, I2C1 SCL, SPI1 TX
GP16 │ Digital I/O           │ UART0 TX, I2C0 SDA, SPI0 RX
GP17 │ Digital I/O           │ UART0 RX, I2C0 SCL, SPI0 CSn
GP18 │ Digital I/O           │ UART0 CTS, I2C1 SDA, SPI0 SCK
GP19 │ Digital I/O           │ UART0 RTS, I2C1 SCL, SPI0 TX
GP20 │ Digital I/O           │ UART1 TX, I2C0 SDA, SPI0 RX
GP21 │ Digital I/O           │ UART1 RX, I2C0 SCL, SPI0 CSn
GP22 │ Digital I/O           │ UART1 CTS, I2C1 SDA, SPI0 SCK
GP26 │ Digital I/O + ADC0    │ UART1 CTS, I2C1 SDA, SPI1 SCK
GP27 │ Digital I/O + ADC1    │ UART1 RTS, I2C1 SCL, SPI1 TX
GP28 │ Digital I/O + ADC2    │ UART0 TX, I2C0 SDA, SPI1 RX


POWER AND SPECIAL PINS:
=================================

VBUS      │ 5V from USB (when connected via USB)
VSYS      │ Main power supply (2V to 5V)
3V3(OUT)  │ Regulated 3.3V output (max 300mA)
3V3_EN    │ Enables 3.3V regulator (LOW = off)
ADC_VREF  │ Reference voltage for ADC converters
RUN       │ Microcontroller reset (LOW = reset)
GND       │ Ground (multiple pins)


COMMUNICATION INTERFACES:
==========================

UART (Serial):
─────────────
• UART0: GP0(TX), GP1(RX), GP2(CTS), GP3(RTS)
• UART1: GP4(TX), GP5(RX), GP6(CTS), GP7(RTS)
• Multiple alternative configurations available

I2C:
────
• I2C0: GP0/4/8/12/16/20(SDA), GP1/5/9/13/17/21(SCL)
• I2C1: GP2/6/10/14/18/22/26(SDA), GP3/7/11/15/19/27(SCL)

SPI:
────
• SPI0: Multiple pin configurations
• SPI1: Multiple pin configurations
• Pins: RX(MISO), TX(MOSI), SCK(Clock), CSn(Chip Select)

PWM:
────
• 8 PWM channels (16 independent outputs)
• Any GPIO pin can be configured as PWM

ADC (Analog-to-Digital Converter):
─────────────────────────────────
• 4 channels: GP26(ADC0), GP27(ADC1), GP28(ADC2), Temp(ADC3)
• Resolution: 12-bit
• Internal or external reference (ADC_VREF)

PICO W SPECIAL FEATURES:
=========================

WiFi:
─────
• CYW43439 Chip
• IEEE 802.11 b/g/n
• Frequency: 2.4GHz
• Integrated PCB antenna
• WPA/WPA2 Support

Bluetooth:
──────────
• Bluetooth 5.2
• Bluetooth Low Energy (BLE)
• Shares chip with WiFi (CYW43439)

Internal LED:
───────────
• LED connected to the WiFi chip
• Software controlled
• Not directly connected to GPIO pins


TECHNICAL SPECIFICATIONS:
=======================

Microcontroller: RP2040 (ARM Cortex-M0+ dual-core)
Clock: Up to 133MHz
RAM: 264KB SRAM
Flash: 2MB
Operating Voltage: 1.8V to 5.5V (input)
Logic Voltage: 3.3V
Current per Pin: Max 12mA
Temperature: -20°C to +70°C
Dimensions: 51mm x 21mm


IMPORTANT NOTES:
=================

1. All GPIO pins are 3.3V tolerant
2. ADC pins also function as digital GPIOs
3. Each pin can have multiple functions (mux)
4. PWM available on all GPIO pins
5. Configurable internal pull-up/pull-down
6. WiFi and Bluetooth share the same chip
7. Internal LED does not occupy a GPIO pin
8. Multiple power supply options
9. Reset via RUN pin or BOOTSEL button
10. Compatible with MicroPython and C/C++
*/


#include <stdint.h>

#define TO_UINT8_T(value) (uint8_t)(value)

#define JOYSTICK_VRX_PIN TO_UINT8_T(27)
#define JOYSTICK_VRY_PIN TO_UINT8_T(26)
#define JOYSTICK_BUTTON TO_UINT8_T(22)

#define BUZZER_A_PIN TO_UINT8_T(21)
#define BUZZER_B_PIN TO_UINT8_T(10)

#define LED_RED_PIN   TO_UINT8_T(13)
#define LED_GREEN_PIN TO_UINT8_T(11)
#define LED_BLUE_PIN  TO_UINT8_T(12)

#define WS2812B_MATRIX_PIN TO_UINT8_T(7)

#define SSD1306_SDA_PIN TO_UINT8_T(14)
#define SSD1306_SCL_PIN TO_UINT8_T(15)
#define SSD1306_ADDR    TO_UINT8_T(0x3C)

#define PUSH_BUTTON_A TO_UINT8_T(5)
#define PUSH_BUTTON_B TO_UINT8_T(6)



#endif