# Bare-Metal Digital Clock on STM32F407 (DS1307 RTC + 16x2 LCD)

A bare-metal embedded C project built from scratch (no HAL/LL libraries) on the **STM32F407G-DISC1** microcontroller. It interfaces with a **DS1307 I2C Real-Time Clock** and a **16x2 HD44780 Character LCD** in 4-bit parallel mode, driven by a 1 Hz **ARM Cortex-M4 SysTick** interrupt.

![Hardware Setup](docs/image.jpeg)


---

## Features
- **100% Bare-Metal Register-Level Drivers (`drivers/`):** Custom peripheral drivers (`GPIO`, `I2C`, `RCC`) written directly from the STM32F407 Reference Manual (`RM0090`).
- **DS1307 RTC Driver (`device/src/ds1307.c`):**
  - Standard Mode (`100 kHz`) I2C communication with Repeated Start (`Sr`) sequences.
  - Binary-Coded Decimal (BCD) to binary conversion.
  - Supports both **12-hour (AM/PM)** and **24-hour** formats.
  - Automatic oscillator startup (`CH` bit clearing) and `CR2032` battery backup support.
- **16x2 Character LCD Driver (`device/src/lcd.c`):**
  - 4-bit parallel interface (`D4–D7`) with HD44780U power-on initialization sequence.
  - Flicker-free in-place DDRAM cursor updates every second.
- **Exact 1 Hz Tick:** Driven by the Cortex-M4 **SysTick** timer exception (`16 MHz` HSI clock) without blocking delay loops in `main()`.
- **SWV ITM Debug Support:** Optional `printf` redirection over Serial Wire Viewer (SWV) Port 0.

---

## Demo
Watch the live clock ticking on the 16x2 LCD:

<!-- After pushing to GitHub, edit README.md in the browser and drag-and-drop demo_video.mp4 here to embed an inline playable video -->
[Watch Demo Video](docs/video.mp4)

---

## Hardware Requirements
- **MCU Board:** STM32F407G-DISC1 (STM32F407VGT6)
- **RTC Module:** Tiny RTC I2C Module (DS1307 + 32.768 kHz crystal + `CR2032` cell)
- **Display:** 16x2 Character LCD (HD44780U controller)
- **Passives:**
  - `1 kΩ` resistor (for `V0` contrast pin to `GND`, or `10 kΩ` potentiometer)
  - `1 kΩ` (or `220 Ω`) resistor (for LCD backlight LED anode `A` to `5V`)

---

## Pinout & Wiring Connections

### 1. DS1307 RTC Module (`I2C1` — AF4, Open-Drain)
| DS1307 Pin | STM32F407 Pin | Description |
| :--- | :--- | :--- |
| **VCC** | `5V` | 5V Power Supply (`4.5V–5.5V` required by DS1307) |
| **GND** | `GND` | Common Ground |
| **SCL** | `PB6` | I2C1 Serial Clock (`100 kHz`, 5V-tolerant `FT` pin) |
| **SDA** | `PB7` | I2C1 Serial Data (5V-tolerant `FT` pin) |

### 3. 16x2 Character LCD (4-Bit Parallel Mode)
| LCD Pin | Label | STM32F407 / Power | Description |
| :--- | :--- | :--- | :--- |
| **1** | `VSS` | `GND` | Ground |
| **2** | `VDD` | `5V` | Logic Supply (`5V`) |
| **3** | `V0` | `GND` (via `1 kΩ`) | Contrast Adjustment |
| **4** | `RS` | `PD0` | Register Select (`0` = Command, `1` = Data) |
| **5** | `R/W` | `PD1` | Read/Write (`0` = Write) |
| **6** | `E` | `PD2` | Enable Strobe (`HIGH -> LOW` latch) |
| **7–10** | `DB0–DB3` | *Unconnected* | Unused in 4-bit mode |
| **11–14** | `DB4–DB7` | `PD3–PD6` | 4-Bit Data Bus |
| **15** | `A (LED+)` | `5V` (via `1 kΩ`) | Backlight Anode |
| **16** | `K (LED-)` | `GND` | Backlight Cathode |

---

## Project Architecture

```text
├── core/
│   ├── inc/
│   │   └── main.h
│   └── src/
│       └── main.c                        # Application entry point, SysTick 1 Hz timer, & formatting
├── drivers/
│   ├── inc/
│   │   ├── stm32f407xx.h                 # MCU memory map & register definitions
│   │   ├── stm32f407xx_gpio_driver.h
│   │   ├── stm32f407xx_i2c_driver.h
│   │   └── stm32f407xx_rcc_driver.h
│   └── src/
│       ├── stm32f407xx_gpio_driver.c
│       ├── stm32f407xx_i2c_driver.c
│       └── stm32f407xx_rcc_driver.c
├── device/
│   ├── inc/
│   │   ├── ds1307.h
│   │   └── lcd.h
│   └── src/
│       ├── ds1307.c                      # DS1307 I2C RTC driver
│       └── lcd.c                         # HD44780 16x2 4-bit LCD driver
└── docs/
    ├── hardware_setup.jpg
    └── demo_video.mp4
