# Pong for STM32 Blue Pill 

A classic, Pong game built for the **STM32F103C8T6 (Blue Pill)** microcontroller. This project utilizes hardware peripherals, direct GPIO manipulation, and precise timing loops, inturrupts to implement retro arcade physics, paddle controls, and collision detection on embedded hardware.

## Project Architecture

The codebase is organized based on an STM32CubeMX CMake structure:
- **`Core/`**: Contains the main execution loop (`main.c`), hardware initialization codes, and core game logic (ball physics, paddle movement, collision handling).
- **`Drivers/`**: Contains the STM32F1xx HAL (Hardware Abstraction Layer) and CMSIS driver files.
- **`pong.ioc`**: The STM32CubeMX configuration file containing pinout mapping, clock configurations, and peripheral initializations.
- **`CMakeLists.txt` & `cmake/`**: Build configuration files for compiling the project using the ARM GCC toolchain.

---

## Hardware Requirements & Setup

To run this project, you will need the following hardware components:

1. **Microcontroller:** STM32F103C8T6 (Blue Pill) board.
2. **Display:** [An OLED display like the SSD1306 via I2C]
3. **Controls:** [2x Push buttons]
4. **Programmer:** ST-Link V2 (or equivalent SWD debugger).

### Pin Mapping (Configured via `pong.ioc`)

| Peripheral Component | STM32 Pin | Mode / Function |
| :--- | :--- | :--- |
| **Display SDA / MOSI** | `[PB7]` | I2C1_SDA / SPI1_MOSI |
| **Display SCL / SCK** | `[PB6]` | I2C1_SCL / SPI1_SCK |
| **Player 1 Up Button** | `[GPIO_PIN_8]` | GPIO_Input (Pull-up) |
| **Player 1 Down Button**| `[GPIO_PIN_9]` | GPIO_Input (Pull-up) |
| **Player 2 (AI)** |

---

## Technical Features

- **Embedded Engine:** Custom 2D physics engine calculated entirely on the microcontroller CPU.
- **Hardware-Driven AI:** Paddle 2 features an autonomous algorithm utilizing predictive tracking logic to counter the ball's trajectory.
- **Interrupt/Timer Based Precision:** Smooth frame rates and game ticks managed via internal hardware timers (`TIMx`).
- **Low-Level Collisions:** Tailored boundary checks handling hardware-level screen buffer updates.

---

## Building and Flashing

### Prerequisites

Ensure you have the following toolchains installed on your development machine:

### Prerequisites

Ensure you have the following toolchains, drivers, and configuration utilities installed on your development machine:

* **STM32 Configuration & Code Generation:**
    * [STM32CubeMX](https://www.st.com/en/development-tools/stm32cubemx.html) – The graphical configuration tool used to manage the project's clock tree, peripheral pinouts, and to maintain the `pong.ioc` file.
* **Hardware Debugger & USB Drivers:**
    * [STSW-LINK009 USB Driver](https://www.st.com/en/development-tools/stsw-link009.html) – Mandatory ST-Link V2 USB drivers required for Windows to recognize your debugger and successfully enumerate the Blue Pill board. *(Note: Typically bundled automatically if using Linux/macOS package managers or full IDEs).*
* **Compilation & Build Automation:**
    * [ARM GNU Toolchain](https://developer.arm.com/Tools%20and%20Software/GNU%20Toolchain) (`arm-none-eabi-gcc`) – Compiler for bare-metal ARM Cortex-M microcontrollers.
    * [CMake](https://cmake.org/download/) (v3.22 or higher) – Build system generator.
* **Flashing & Binary Utility:**
    * [STM32CubeProgrammer](https://www.st.com/en/development-tools/stm32cubeprog.html) – All-in-one multi-OS software used to read, write, flash, and verify the compiled `.bin`/`.elf` binaries to the Blue Pill internal flash via SWD.
###Circuit Diagram
```
             +---------------------+
             |  STM32 BLUE PILL    |
             |                     |
             |                PC13 |---+ [On-board LED]
             |                     |
             |   [I2C1]        PB6 |---> SCL  +----------------+
             |                 PB7 |---> SDA  |  SSD1306 OLED  |
             |                     |          |   128x64 px    |
             |                     |          +----------------+
             |   [EXTI]        PA8 |<--- [Push-Button 1 (Up)]
             |                 PA9 |<--- [Push-Button 2 (Down)]
             +---------------------+
```
### Compilation Steps

1. Clone the repository:
   ```bash
   git clone [https://github.com/saharshkappa/pong.git](https://github.com/saharshkappa/pong.git)
   cd pong
2. To FLash, connect the STM32 blue pill wing ST-Link V2(or equivalent SWD debugger) and using the STM32CubeProgrammer upload the pong.elf file in 
```
build/Debug
```
