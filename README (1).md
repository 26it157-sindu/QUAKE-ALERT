# QuakeAlert – Classroom Vibration Alarm

A simple Arduino Uno project that detects nearby vibration using an SW-420 sensor and raises a visual and audible alarm. Built as a classroom demonstration of sensors, debouncing, and non-blocking timing with `millis()`.

> **Disclaimer:** This is an educational demo. It is **NOT** a real earthquake early-warning or life-safety device. Do not rely on it for safety.

## Features

- Detects vibration with an SW-420 sensor
- Triggers an alert only after multiple vibrations within a short time window (reduces false alarms)
- 16x2 I2C LCD shows the current status
- Green LED = normal, Red LED = alert
- Pulsing buzzer during alerts (non-blocking, no `delay()` in the main loop)
- Auto-resets to normal after the shaking stops
- Serial Monitor output for debugging

## Components

| Component | Qty |
|---|---|
| Arduino Uno | 1 |
| SW-420 vibration sensor module | 1 |
| 16x2 LCD with I2C backpack | 1 |
| Active buzzer | 1 |
| Green LED | 1 |
| Red LED | 1 |
| 220 Ω resistor | 2 |
| Breadboard and jumper wires | – |

## Wiring

| Part | Part Pin | Arduino Pin |
|---|---|---|
| SW-420 | VCC | 5V |
| SW-420 | GND | GND |
| SW-420 | DO | D2 |
| I2C LCD | VCC | 5V |
| I2C LCD | GND | GND |
| I2C LCD | SDA | A4 |
| I2C LCD | SCL | A5 |
| Active buzzer | + | D8 |
| Active buzzer | – | GND |
| Green LED | long leg via 220 Ω | D9 |
| Green LED | short leg | GND |
| Red LED | long leg via 220 Ω | D10 |
| Red LED | short leg | GND |

## Software Setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Install the **LiquidCrystal I2C** library (by Frank de Brabander) via *Sketch → Include Library → Manage Libraries*.
3. Open `QuakeAlert.ino` (keep it inside a folder named `QuakeAlert`).
4. Select *Tools → Board → Arduino Uno* and the correct COM port.
5. Click **Upload**.

## How It Works

1. On startup the LCD shows "QuakeAlert / Starting..." and then enters **NORMAL** mode (green LED on).
2. Each new vibration pulse from the SW-420 is counted (with a 60 ms debounce).
3. If **4 vibrations** occur within **1.5 seconds**, the system enters **ALERT** mode: red LED on, buzzer pulsing, LCD shows "SHAKING DETECTED".
4. The alert lasts at least **8 seconds** and returns to normal once there has been no vibration for **5 seconds**.

## Configuration

Adjust these constants at the top of the sketch:

| Constant | Default | Purpose |
|---|---|---|
| `VIBRATION_COUNT_FOR_ALERT` | 4 | Vibrations needed to trigger the alert |
| `VIBRATION_WINDOW_MS` | 1500 | Time window for counting vibrations |
| `DEBOUNCE_MS` | 60 | Ignore pulses closer together than this |
| `MIN_ALERT_TIME_MS` | 8000 | Minimum alert duration |
| `STABLE_TIME_TO_RESET_MS` | 5000 | Quiet time required before reset |
| `BUZZER_ON_TIME_MS` / `BUZZER_OFF_TIME_MS` | 250 | Buzzer beep pattern |
| `SENSOR_ACTIVE_STATE` | `HIGH` | Set to `LOW` if your module outputs LOW on vibration |

## Troubleshooting

- **LCD blank:** change the I2C address `0x27` to `0x3F` and adjust the contrast screw on the I2C backpack.
- **Alert triggers constantly or never:** flip `SENSOR_ACTIVE_STATE` between `HIGH` and `LOW`, and tune the blue potentiometer on the SW-420 for sensitivity.
- **No debug output:** open the Serial Monitor at **9600 baud**.
- **Upload errors:** check the board and COM port selection.

## Project Structure

```
QuakeAlert/
├── QuakeAlert.ino
└── README.md
```

## License

Released under the MIT License. Feel free to use and modify for learning and classroom projects.
