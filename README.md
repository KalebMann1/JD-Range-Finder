# Junior Design Ultrasonic Range Finder (MSP430)

This project implements an ultrasonic range finder on the MSP430G2553 as part
of a junior design course. The system measures distance using an HC-SR04-style
ultrasonic sensor, converts the echo timing into distance, and displays the
result on a character LCD along with the current PWM duty cycle setting.

The firmware is written in C for the MSP430 using direct register access and
a small hardware abstraction layer in `Junior_Design_Header.h`.

---

## Hardware Overview

- **Microcontroller:** TI MSP430G2553
- **Peripherals:**
  - Ultrasonic distance sensor (trigger + echo)
  - Character LCD (4-bit or 8-bit parallel interface)
  - On-board LEDs on P1.0 and P1.1
  - Potentiometer connected to ADC input (distance-related or duty-cycle control)
- **Supporting circuitry:**
  - Power regulation and decoupling
  - Timing components for the MSP430 clock
  - Headers for sensor and LCD connections

All low-level initialization (clock, watchdog timer, GPIO, ADC, timers, and I²C
if used) is handled inside `Init_HW()` defined in `Junior_Design_Header.h`.

---

## Firmware Behavior

The `main.c` file implements a simple measurement-and-display loop:

1. **Initialization**
   - Stops the watchdog, configures system clocks, timers, GPIO, ADC, and I/O
     for the ultrasonic sensor and LCD via `Init_HW()`.
   - Initializes the LCD with `LCD_Initialize()`.
   - Turns on LEDs on `P1.0` and `P1.1`.
   - Displays the splash message **"Junior Design"** on the first line.

2. **Main Loop**
   - Toggles the LED on `P1.0` every 500 ms as a heartbeat indicator.
   - Refreshes the splash text on the LCD.
   - Reads the potentiometer through the ADC with `ADC_Read()` and scales it
     into a PWM duty cycle `Duty` in the range 0–99%.
   - Triggers an ultrasonic measurement using `Ultrasonic_Trigger()`.
   - Waits the required time for the echo to return.
   - Reads the echo timing with `Ultrasonic_Echo_Read()`, which returns a count
     proportional to the round-trip flight time.
   - Converts the raw count into:
     - Distance in **millimeters**
     - Distance in **inches** with one decimal place
   - Formats a status line with `sprintf` and prints it on the second LCD line:

     ```text
     <distance_mm>mm <distance_in>in <Duty>%
     ```

   - Delays briefly and repeats.

---

## Distance Calculations

Given the raw echo count `d1` (in 10 µs units):

- Millimeters:

  ```c
  // approximate: (d1 * 3.4) / 2.0
  int distance_mm = (int)((float)d1 * 3.4f / 2.0f);
