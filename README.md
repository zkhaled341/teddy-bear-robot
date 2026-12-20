# Teddy Bear Wheelchair – Autonomous Robot (ENGG*1100)

Arduino code for a robot prototype built by a team of 6 in ENGG*1100 (Engineering & Design I) at the University of Guelph. The robot was built from a Meccano kit and an Arduino and had to pass balance, weight and maneuverability tests and launch an object into a target bin.

I wrote the Arduino code for the team.

## What's in this repo

| Sketch | What it does |
|---|---|
| `Prototype_Code/` | First motor test: drives a DC motor forward at full speed through a motor driver (IN1/IN2 direction pins, PWM speed on EN), then stops. |
| `PrototypeCode2.0/` | Switch-triggered drive sequence: waits for a toggle switch, debounces it, drives forward 3 s, pauses 2 s, reverses 3 s, then waits for the switch to reset before it can run again. |
| `PrototypeCatapult/` | Launcher control: the same switch and debounce logic fires a short, full-power motor burst (400 ms) to swing the catapult arm, then stops and re-arms. |

## Hardware

- Arduino board
- DC motors with an H-bridge motor driver (direction on pins 7/8/9, PWM speed on pin 5)
- Toggle switch on pin 2 using the internal pull-up resistor
- Meccano chassis

## How to run

1. Open a sketch folder in the [Arduino IDE](https://www.arduino.cc/en/software).
2. Select your board and port under **Tools**.
3. Click **Upload**.

## What I learned

- Driving motors with PWM and an H-bridge driver
- Debouncing a mechanical switch in software
- Writing a simple state flow (wait → run → re-arm) so the robot runs exactly once per switch press
