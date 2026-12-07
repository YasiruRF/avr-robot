# ATmega2560 Dual-Node Serial Robot & Controller

> **Academic Integrity Notice:** This is university coursework (MXEN Lab 7). Do not copy or submit any part of it. You may view it and reference it with proper attribution to Yasiru Fernando.

An embedded C **PlatformIO** project for two **ATmega2560** microcontrollers communicating over UART serial: a **Controller** node (reading joystick, LDR, and distance sensors and driving an HD44780 LCD) and a **Robot** node (receiving commands and driving actuators/servos and sensors).

---

## Features

- **Dual PlatformIO Environments** (`platformio.ini`):
  - `[env:Controller]` — compiles `src/Controller.c` (excludes `Robot.c`) for the handheld controller unit.
  - `[env:Robot]` — compiles `src/Robot.c` (excludes `Controller.c`) for the robot unit.
- **Controller Node (`src/Controller.c`)**:
  - Reads analog joystick (`ADC`), light sensor (`LDR`), and distance readings.
  - Formats and transmits packetized control bytes over `serial2` (`UART2`) while logging telemetry to PC (`serial0`).
  - Displays live status on a character **HD44780 LCD**.
- **Robot Node (`src/Robot.c`)**:
  - Receives serial command packets from the controller, reads onboard sensors, and drives PWM/servo outputs.

---

## Tech Stack

- **MCU**: Microchip ATmega2560 (`megaatmega2560`)
- **Language**: Embedded C (AVR-libc)
- **Build System**: PlatformIO (`arduino` / AVR toolchain)
- **Libraries**: Custom `serial`, `adc`, `milliseconds`, and `hd44780` drivers (`lib/`)

---

## How to Build & Flash

1. Open the repository in **VS Code** with the **PlatformIO IDE** extension.
2. Connect the target ATmega2560 board (default port `/dev/ttyACM0`, `115200` baud).
3. Build and upload the desired node:
   ```bash
   # Flash Controller node
   pio run -e Controller -t upload

   # Flash Robot node
   pio run -e Robot -t upload
   ```

---

## What I Built & Learned

- Structured a shared AVR C codebase with dual PlatformIO build environments for two communicating microcontrollers.
- Implemented non-blocking millisecond scheduling, ADC sensor acquisition, HD44780 LCD output, and multi-byte UART packet framing between nodes.

---

## License

All Rights Reserved — see [LICENSE](LICENSE).
