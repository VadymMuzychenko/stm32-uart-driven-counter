# UART-Driven Counter — STM32F103R6

A counter (0–9999) running on STM32, controlled over UART and displayed on a TM1637 7-segment display. Developed in 2023–2024.

The counter increments or decrements automatically. Direction, step size, and counter value can be changed via UART commands or a hardware button.

## Simulation

![Proteus simulation — TM1637 display showing counter value, Virtual Terminal with UART output](./images/simulation.png)

## Pin Configuration

| Pin | Function | Notes |
|-----|----------|-------|
| PA2 | USART2 TX | 9600 baud, 8N1 |
| PA3 | USART2 RX | |
| PB0 | TM1637 CLK | Open-drain, pull-up |
| PB1 | TM1637 DIO | Open-drain, pull-up |
| PB3 | Button | EXTI rising edge, pull-down |

## UART Command Protocol

Commands are case-insensitive. Flags: `C` — counter, `S` — step, `D` — direction, `A` — all.

| Command | Description | Example |
|---------|-------------|---------|
| `GET -C` | Read counter value | → `Counter: 42` |
| `GET -S` | Read step size | → `Step: 1` |
| `GET -D` | Read direction (1 = up, 0 = down) | → `isAdding: 1` |
| `GET -A` | Read all parameters | |
| `SET -C <val>` | Set counter (0–9999) | `SET -C 500` |
| `SET -S <val>` | Set step (1–99) | `SET -S 5` |
| `SET -D <val>` | Set direction (0 or 1) | `SET -D 0` |
| `RESET -C` | Reset counter to 0 | |
| `RESET -A` | Reset everything to defaults | |

## How It Works

- UART reception is interrupt-driven — bytes are collected one at a time until `\r` or `\n`
- A cooperative task scheduler handles the main loop: update counter → display → repeat
- Button press triggers an EXTI interrupt and toggles counting direction via the scheduler

## Dependencies

> **⚠️ This project will not compile as-is.** Two external dependencies are not included in this repository and must be added manually.

### 1. TM1637 Display Library

A third-party library for driving the TM1637 7-segment display over GPIO.

Copy `stm32_tm1637.h` and `stm32_tm1637.c` into `Core/Inc` and `Core/Src` respectively.

Source: https://github.com/embedded-programmer/stm32-tm1637

### 2. Cooperative Task Scheduler

A lightweight task scheduler originally provided as course material. It manages a simple function pointer queue — not a full RTOS.

Copy `scheduler.h` and `scheduler.c` into `Core/Inc` and `Core/Src` respectively.

## Known Limitations

- Counter timing relies on `HAL_Delay(500)` rather than a hardware timer (TIM), so the interval drifts slightly depending on task execution time. For this use case, the precision is acceptable.

## Build

1. Open the project in **STM32CubeIDE**
2. Add the missing dependency files (see above)
3. Build and flash to STM32F103R6

