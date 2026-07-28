# Arduino Software-Controlled Car with Smart Braking

A Bluetooth/serial-controlled 4WD car built on an Arduino Uno that adds an ultrasonic sensor for automatic obstacle braking, a pan servo, and directional/status LEDs on top of basic drive control.

## Board used

Arduino Uno

## Components

| Component | Qty |
|---|---|
| Arduino Uno | 1 |
| L298N (or similar) dual motor driver | 1 |
| DC gear motors | 4 |
| HC-SR04 ultrasonic distance sensor | 1 |
| Micro servo (sensor pan / indicator) | 1 |
| Red LED (warning) | 1 |
| Yellow LEDs (left/right turn indicators) | 2 |
| Flash/spotlight LED | 1 |
| HC-05 Bluetooth module | 1 |
| Chassis, wheels, battery pack | 1 set |

## Wiring

| Arduino Pin | Connects to | Role |
|---|---|---|
| A0 | HC-SR04 Echo | Ultrasonic echo |
| A1 | HC-SR04 Trig | Ultrasonic trigger |
| D3 | Servo signal | Sensor pan / sweep |
| D8 | Motor driver IN1 | Right motor forward/back |
| D7 | Motor driver IN2 | Right motor forward/back |
| D6 | Motor driver IN3 | Left motor forward/back |
| D5 | Motor driver IN4 | Left motor forward/back |
| D2 | Red LED | Warning / brake indicator |
| A2 | Flash LED | Headlight / flash |
| A3 | Switch/buzzer output | Auxiliary |
| A4 | Yellow LED (right) | Right turn indicator |
| A5 | Yellow LED (left) | Left turn indicator |

## How it works

On boot, the servo does a startup sweep (90°→0°→180°→90°) as a self-test, then the loop continuously:

1. Pings the HC-SR04 and computes distance in cm.
2. Reads one command character from Serial/Bluetooth:

| Command | Action |
|---|---|
| `p` | Forward — **auto-brakes and lights the red LED if an obstacle is within 25 cm**, otherwise drives forward with both yellow indicators lit |
| `r` | Backward | 
| `l` | Turn left (left yellow indicator on) |
| `y` | Turn right (right yellow indicator on) |
| `x` | Stop (red + both yellows on) |
| `m` | Flash LED on |
| `b` | Flash LED off |

The smart-braking behavior lives entirely in the `p` (forward) handler: the car simply refuses to drive into anything closer than 25 cm, regardless of what the operator commands.

## Setup

1. Wire the sensor, servo, motor driver, and LEDs per the table above.
2. Open `AutoBreaking_4WD_Car/AutoBreaking_4WD_Car.ino` in Arduino IDE, select your board/port, and upload.
3. Pair the HC-05 (or connect via Serial Monitor at 9600 baud) and send the single-character commands above to drive.

## Extensions

- Make the 25 cm brake threshold configurable over serial instead of hardcoded
- Add a rear ultrasonic sensor for reverse auto-braking too
- Replace the fixed servo self-test sweep with continuous sensor panning while driving, for wider obstacle coverage

## Author

Hashibuzzaman Bhuiyan


## License

This project is licensed under the [PolyForm Strict License 1.0.0](LICENSE) -- viewable for noncommercial/personal use, but redistribution and derivative works are not permitted.

