# STM32 Rover

Bare-metal C firmware for an autonomous rover on an Arm Cortex-M4, with register-level drivers and interrupt-driven I/O.

**Status:** In development

## Goal

**Version 1:** A small wheeled rover that wanders around autonomously, avoiding obstacles on a flat concrete surface.
**Version 2:** Drives a set route, with the ability to start, stop and report status updates over Bluetooth.

> **Note:** Each peripheral I work with for the first time, that driver will be written at register-level. The goal is to better understand the hardware. After that, I will use ST's HAL where it makes sense.

## Hardware and tools

| | |
|---|---|
| **Board** | NUCLEO-L476RG (STM32L476, Arm Cortex-M4) |
| **Language** | C |
| **Build** | CMake + Ninja, Arm GNU toolchain |
| **Configuration** | STM32CubeMX for pins and clocks |
| **CI** | GitHub Actions builds Debug and Release on every push |

## Progress

- [x] M0: Build setup, CI and blinky
- [x] M1: LED driver (GPIO, register level)
- [x] M2: SysTick ms time base (non-blocking)
- [ ] M3: User button driver (interrupts, debouncing)
- [ ] M4: UART log (register-level TX)
- [ ] M5: UART commands (RX interrupt, ring buffer)
- [ ] M6: Finite state machine (idle, drive, avoid, fault)
- [ ] M7: Motor driver + PWM
- [ ] M8: Wheel encoders
- [ ] M9: Speed control
- [ ] M10: Ultrasonic sensor (GPIO trigger + timer input capture)
- [ ] M11: Battery monitor (ADC + voltage divider)
- [ ] M12: IMU and behavior (I2C, gyro heading)
