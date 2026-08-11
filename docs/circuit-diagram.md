# Circuit Diagram — LIYAB Fire Detection System

## Wiring Schematic

```
                          +---------------------+
                          |    ARDUINO UNO      |
                          |                     |
    +----------+          |                     |          +----------+
    | MQ-2     |---AO---->| A0            D6  |--------->| RED LED  |
    | Smoke    |          |                     |          +----------+
    | Sensor   |          |               D4  |--------->| GREEN LED|
    +----------+          |                     |          +----------+
                          |               D5  |--------->| BUZZER   |
    +----------+          |                     |          +----------+
    | IR Flame |---DO---->| D2                  |
    | Sensor   |          |                     |
    +----------+          |                     |
                          |               D0  |<-------->| SIM800L  |
    +----------+          |               D1  |<-------->| GSM      |
    | 16x2 LCD |<--SDA--->| A4 (SDA)           |          | Module   |
    | (I2C)    |<--SCL--->| A5 (SCL)           |          +----------+
    +----------+          |                     |
                          +---------------------+
                                  |     |
                                 GND   5V
```

## Power Connections

```
5V Rail ──────┬──── MQ-2 VCC
              ├──── Flame Sensor VCC
              ├──── LCD VCC
              ├──── SIM800L VCC (use separate 3.7V for SIM800L)
              └──── LEDs (with 220Ω resistors)

GND Rail ─────┬──── MQ-2 GND
              ├──── Flame Sensor GND
              ├──── LCD GND
              ├──── SIM800L GND
              ├──── Buzzer GND
              └──── LEDs GND
```

## Component Details

```
RED LED (D6):        220Ω resistor in series
GREEN LED (D4):      220Ω resistor in series
BUZZER (D5):         Active buzzer, direct drive or via transistor
MQ-2 (A0):          Analog output → Arduino A0
FLAME SENSOR (D2):   Digital output → Arduino D2 (LOW = flame detected)
LCD I2C:             Address 0x27, SDA→A4, SCL→A5
SIM800L:             RX→D0, TX→D1 (SoftwareSerial)
```

## Notes

- SIM800L requires 3.7-4.2V power supply (NOT 5V directly)
- Use a separate LiPo battery or buck converter for SIM800L
- MQ-2 sensor needs 24-48 hour burn-in for accurate readings
- Pull-up resistors for I2C are usually built into the LCD module
