# DoorLockSystem

A keypad-based electronic door lock built on the **ATmega32** microcontroller (AVR), written in C with a layered driver architecture and a **Proteus** circuit simulation for testing without physical hardware.

## Overview

A user enters a numeric password on a 4x4 keypad. If it matches the stored code, the LCD shows a welcome message and a relay/solenoid pin is driven to unlock the door. Wrong entries are tracked with an attempt counter — after repeated failures, the system triggers an alarm buzzer and locks itself until reset.

## Features

- **Password entry** via a 4x4 matrix keypad, confirmed with `=` (or cleared with `c`)
- **16x2 LCD** feedback at every step (prompts, welcome message, error messages)
- **Door actuation** on correct password via a dedicated output pin (relay/solenoid driver stage)
- **Failed-attempt tracking**: wrong entries prompt a retry with an LED blink; after 3 consecutive failures the system sounds an alarm buzzer and halts, requiring a manual reset
- **Audible feedback**: a short beep on success, a longer alarm buzzer on lockout
- **Custom LCD character** (a smiley) shown on successful entry
- **Proteus simulation** of the full circuit for testing before flashing real hardware

## Hardware

- ATmega32 microcontroller (8 MHz)
- 16x2 character LCD (parallel interface)
- 4x4 matrix keypad
- Door actuator (relay/solenoid — not included in this repo, driven via a digital output)
- Buzzer
- Status LEDs

### Pin connections

| Peripheral | Signal | Pin |
|---|---|---|
| LCD | Data bus | PORTA |
| LCD | RS | PORTB.0 |
| LCD | RW | PORTB.1 |
| LCD | E | PORTB.2 |
| Keypad | Rows (R1–R4) | PORTD.0 – PORTD.3 |
| Keypad | Columns (C1–C4) | PORTD.4 – PORTD.7 |
| Door lock actuator | Drive pin | PORTC.1 |
| Alarm indicator | Drive pin | PORTC.0 |
| Buzzer | Beep/alarm | PORTB.3 |
| LED — Correct password | Blink | PORTB.5 |
| LED — Wrong password | Blink | PORTB.6 |

## Repository structure

```
DoorLockSystem/
├── Door_Lock/          AVR C source (Atmel Studio project)
│   ├── DIO_*            Digital I/O driver (GPIO HAL)
│   ├── LCD_*            Character LCD driver
│   ├── KPD_*            4x4 keypad driver
│   ├── STD_TYPES.h      Standard type definitions
│   ├── BIT_MATH.h       Bit manipulation macros
│   └── main.c           Door lock application logic
└── Door_Lock.pdsprj    Proteus (ISIS) circuit simulation project file
```

Each driver follows the same layered pattern: an `_interface.h` (public API), `_private.h` (register/internal definitions), `_configer.h` (user-editable configuration, e.g. pin assignments), and a `_program.c` (implementation).

## How it works

1. The LCD prompts `Enter Password`. Digits are entered via the keypad and confirmed with `=` (or cleared/restarted with `c`).
2. If the entered value matches the hardcoded password, the LCD shows a `Welcome` message with a smiley, an LED blinks, a short beep sounds, and the lock output is driven high briefly to unlock the door.
3. If the value is wrong, the LCD shows `Wrong Password / Try Again`, an LED blinks, and an attempt counter increments.
4. After 3 consecutive wrong attempts, the LCD shows `Access Denied`, the buzzer sounds a longer alarm, an alarm output pin is driven, and the system halts in an infinite loop until reset (e.g. by power-cycling or externally resetting the MCU).
5. On success, the attempt counter resets and the cycle repeats for the next entry.

## Notes

- The password and lockout threshold (3 attempts) are hardcoded in `Door_Lock/main.c` — adjust them there for a different setup.
- The lockout state is a hard `while(1)` halt, so recovering from it requires a hardware reset.

## Author

[eiad20](https://github.com/eiad20)
