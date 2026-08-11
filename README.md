# 🔥 LIYAB System — Fire & Smoke Detection with SMS Alert

An Arduino-based fire and smoke detection system that sends SMS alerts and makes phone calls when danger is detected.

## Features

- 🔴 **Smoke Detection** — MQ-2 gas sensor monitors air quality levels
- 🔥 **Flame Detection** — Infrared flame sensor detects active fire
- 📱 **SMS Alert** — Sends SMS notification via GSM SIM module when fire is detected
- 📞 **Auto Call** — Automatically dials emergency contact number
- 📟 **LCD Display** — Real-time smoke level and flame status on 16x2 I2C LCD
- 🔊 **Buzzer Alarm** — Audible alert when thresholds are exceeded
- 💡 **LED Indicators** — Red (danger) and Green (safe) status LEDs
- 🔄 **Anti-Spam Cooldown** — 60-second cooldown between alerts to prevent SMS flooding

## Hardware Components

| Component | Purpose |
|-----------|---------|
| Arduino Uno/Nano | Microcontroller |
| MQ-2 Smoke Sensor | Gas/smoke detection (analog) |
| IR Flame Sensor | Fire detection (digital) |
| SIM800L/SIM900 GSM Module | SMS & call alerts |
| 16x2 LCD (I2C) | Display status |
| Buzzer | Audible alarm |
| Red LED | Danger indicator |
| Green LED | Safe indicator |

## Circuit Connections

| Pin | Component |
|-----|-----------|
| A0 | MQ-2 Smoke Sensor (analog out) |
| D0/D1 | SIM Module (RX/TX via SoftwareSerial) |
| D2 | Flame Sensor (digital out) |
| D4 | Green LED |
| D5 | Buzzer |
| D6 | Red LED |
| A4 (SDA) | LCD I2C Data |
| A5 (SCL) | LCD I2C Clock |

## How It Works

```mermaid
flowchart TD
    A[System Start] --> B[Initialize LCD, Sensors, GSM]
    B --> C[Read Smoke Level & Flame Status]
    C --> D{Smoke > 250 OR Flame Detected?}
    D -->|No| E[🟢 Safe State]
    E --> F[Green LED ON / Red OFF / Buzzer OFF]
    F --> C
    D -->|Yes| G[🔴 Alarm State]
    G --> H[Red LED ON / Buzzer ON]
    H --> I{Cooldown Passed?}
    I -->|Yes| J[📱 Send SMS Alert]
    J --> K[📞 Auto-Dial Emergency Contact]
    K --> C
    I -->|No| C
```

### System Flow

1. System continuously reads smoke level (analog) and flame status (digital)
2. LCD displays real-time smoke level and system status
3. If smoke exceeds threshold (250) OR flame is detected:
   - Red LED turns ON, green LED turns OFF
   - Buzzer sounds alarm
   - SMS sent to emergency contact
   - Auto-dials emergency phone number
4. When safe: green LED ON, red LED OFF, buzzer OFF
5. 60-second cooldown prevents repeated SMS spam during sustained alarm

## Circuit Diagram

See full wiring schematic: [`docs/circuit-diagram.md`](docs/circuit-diagram.md)

```
    +----------+                +-------------+              +----------+
    | MQ-2     |----A0-------->|             |----D6------->| RED LED  |
    | Smoke    |               |             |----D4------->| GREEN LED|
    +----------+               |   ARDUINO   |----D5------->| BUZZER   |
    +----------+               |     UNO     |              +----------+
    | IR Flame |----D2-------->|             |
    | Sensor   |               |             |----D0/D1---->| SIM800L  |
    +----------+               |             |              | GSM      |
    +----------+               |             |              +----------+
    | 16x2 LCD |<---I2C------->| A4/A5       |
    +----------+               +-------------+
```

## Libraries Required

- `LiquidCrystal_I2C` — install via Arduino Library Manager
- `SoftwareSerial` — built-in with Arduino IDE

## Setup

1. Install [Arduino IDE](https://www.arduino.cc/en/software)
2. Install `LiquidCrystal_I2C` library (Sketch → Include Library → Manage Libraries)
3. Connect hardware per circuit diagram above
4. **Update phone numbers** in `LIYAB_System.ino`:
   ```cpp
   const char PHONE_SMS[]  = "+63XXXXXXXXXX";   // Your SMS recipient
   const char PHONE_CALL[] = "+63XXXXXXXXXX";   // Your call number
   ```
5. Insert a SIM card with load/credits into the GSM module
6. Upload sketch to Arduino
7. Open Serial Monitor (9600 baud) to verify readings

## Configuration

```cpp
#define SMOKE_THRESHOLD   250       // Adjust based on your environment
#define ALERT_COOLDOWN    60000UL   // Time between alerts (ms)
#define ALARM_DURATION    5000      // Call duration (ms)
#define LOOP_DELAY        500       // Sensor read interval (ms)
```

## Project Structure

```
├── LIYAB_System/
│   └── LIYAB_System.ino    # Main Arduino sketch
├── README.md
└── .gitignore
```

## Author

Matthew Laxamana — [@Bootloader1z](https://github.com/Bootloader1z)

## License

MIT
