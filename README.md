# ATmega32 Line-Following Robot

**Repository maintainer:** Yomna Elbaalawy

Modular AVR-GCC firmware for a two-wheel line-following robot built around an ATmega32 microcontroller, an L298N dual H-bridge, and three digital infrared reflectance sensors.

## Behavior

The controller samples left, center, and right sensors every 10 ms and adjusts the two motor speeds using a simple rule-based controller. It follows a dark line on a lighter surface, makes stronger corrections when the line is detected at an outer sensor, and searches in the last known direction if the line is temporarily lost.

This implementation is a clean starter firmware for the stated hardware configuration. It does not claim to implement mapping, obstacle detection, or autonomous navigation beyond line following.

## Hardware assumptions

- ATmega32 clock: 16 MHz (change `F_CPU` and the Makefile if your clock differs).
- Two brushed DC motors connected to the L298N left/right output channels.
- Three digital IR sensor modules with **active-low line detection**: output LOW over the dark line and HIGH over the background.
- L298N `ENA`/`ENB` enable jumpers are removed so the MCU can provide PWM.
- The motor supply is appropriate for the motors, and MCU, sensors, and L298N logic share a common ground.

Sensor count, output polarity, motor polarity, and chassis response vary. Confirm the wiring and test with the wheels lifted before running the robot on the floor.

## Pin mapping

| Function | ATmega32 pin | AVR signal | Connect to |
| --- | --- | --- | --- |
| Left sensor | `PA0` | `ADC0` / `PA0` | Digital output of left IR module |
| Center sensor | `PA1` | `ADC1` / `PA1` | Digital output of center IR module |
| Right sensor | `PA2` | `ADC2` / `PA2` | Digital output of right IR module |
| Left motor direction 1 | `PB0` | `PB0` | L298N `IN1` |
| Left motor direction 2 | `PB1` | `PB1` | L298N `IN2` |
| Right motor direction 1 | `PB2` | `PB2` | L298N `IN3` |
| Left motor PWM enable | `PB3` | `OC0` | L298N `ENA` |
| Right motor direction 2 | `PB4` | `PB4` | L298N `IN4` |
| Right motor PWM enable | `PD7` | `OC2` | L298N `ENB` |

The exact motor output direction depends on how each motor is wired. If forward/backward is reversed, swap that motor's two output leads or adjust the direction mapping in `src/motor.c`.

## Repository layout

```text
ATmega32-Line-Follower/
├── include/
│   ├── line_follower.h
│   └── motor.h
├── src/
│   ├── line_follower.c
│   ├── main.c
│   └── motor.c
├── Makefile
└── README.md
```

## Build

Install AVR-GCC, AVR Libc, GNU Make, and `avrdude` (for programming), then run:

```sh
make
```

The build produces `line_follower.elf` and `line_follower.hex`. To remove generated files:

```sh
make clean
```

Set the correct programmer, port, and MCU clock for your board before flashing. A typical `avrdude` command depends on your programmer and wiring; no programmer-specific command is hard-coded here.

## Calibration

Tune the speed constants near the top of `src/line_follower.c` for the chassis, surface, battery, and motor driver. If the sensors output HIGH over the line, change the three sensor tests in `read_line_pattern()` to treat HIGH as detected. If the robot steers away from the line, verify sensor order and motor wiring before changing the control rules.

The current controller uses fixed speed values and discrete sensor patterns. For smoother tracking, the next iteration could add analog sensor readings, a weighted position estimate, PID control, configurable intersection handling, and a serial calibration mode.

## Safety and test procedure

1. Verify the motor supply voltage and common ground.
2. Power the MCU and sensor modules separately from the motor supply where required by their specifications.
3. Test sensor polarity by checking the digital outputs over the line and background.
4. Lift the wheels, power the robot, and confirm that forward and turning commands match the intended motor directions.
5. Begin with reduced speed and increase it only after the sensor response and steering behavior are stable.
