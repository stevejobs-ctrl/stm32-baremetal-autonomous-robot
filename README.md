# STM32 Bare-Metal Autonomous Car

An obstacle-avoiding car on an **STM32F103C8T6**, written in C at register level (CMSIS, no HAL) and driven by a table-based finite state machine.

<img src="docs/images/chassis.jpg" alt="Car chassis with its electronics" width="400">

## Hardware
- STM32F103C8T6 board
- HC-SR04 ultrasonic sensor (front)
- L293D motor driver: one drive motor, one steering motor
- Two 18650 cells with a 2S BMS

| STM32 pin | Signal | Function |
| :--- | :--- | :--- |
| `PA0` | L293D `EN1` | Drive motor speed (`TIM2_CH1`, 8 kHz PWM) |
| `PB6` / `PB7` | L293D `IN1` / `IN2` | Drive direction |
| `PA5` / `PA7` | L293D `IN3` / `IN4` | Steering |
| `PB0` | HC-SR04 `TRIG` | 10 µs pulse every 60 ms (`TIM3_CH3`) |
| `PA6` | HC-SR04 `ECHO` | Input capture (`TIM3`) |

> `PA6` is **not 5 V tolerant**. Drop the HC-SR04 `ECHO` signal to 3.3 V with a voltage divider.

## State machine

<img src="docs/images/state.png" alt="State machine" width="450">

The car drives forward until something is closer than 20 cm. It brakes, reverses until 40 cm is clear (2 s at most), then turns right and left on alternate runs.

Transitions live in one table, `state_transitions[]` in `Src/navigation.c`. State timing uses a 1 ms `SysTick` and never blocks.

## Build and flash
1. In STM32CubeIDE, create an STM32F103C8T6 project with the CMSIS device headers.
2. Add the `Inc`, `Src` and `Startup` files and use `STM32F103C8TX_FLASH.ld`.
3. Define `STM32F103xB`, build, and flash with an ST-Link.

## Limitations
- One fixed front sensor: the car cannot check which side is clear before turning.
- Nothing watches for obstacles behind while reversing.
- A missing echo keeps the last reading.
