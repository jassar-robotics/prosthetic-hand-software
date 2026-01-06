# SCS0009 Servo Position Control with ESP32

This project controls a Feetech SCS0009 serial bus servo using an ESP32, moving it between 0° and 180° positions.

## Hardware Setup

### Components
- ESP32 development board
- Feetech SCS0009 serial bus servo
- 5V power supply for servo (do NOT power from ESP32's 5V pin)

### Wiring

| ESP32 Pin | Servo Wire | Description |
|-----------|------------|-------------|
| GPIO 27   | TX (Yellow)| Data line   |
| GPIO 26   | RX (Yellow)| Data line (same wire, half-duplex) |
| GND       | GND (Brown)| Ground      |
| -         | VCC (Red)  | 5V external power |

**Important:** The SCS0009 uses half-duplex TTL serial communication. TX and RX on the ESP32 connect to the same data wire on the servo.

### Servo Connector Pinout
```
┌─────────────────┐
│  SCS0009 Servo  │
│                 │
│  Red   = VCC (5V)
│  Brown = GND
│  Yellow = Data (TX/RX)
└─────────────────┘
```

## Software Setup

### Prerequisites
1. Arduino CLI installed
2. ESP32 board package installed:
   ```bash
   arduino-cli core install esp32:esp32
   ```
3. SCServo library installed:
   ```bash
   arduino-cli lib install SCServo
   ```

### Upload Code
```bash
arduino-cli compile --fqbn esp32:esp32:esp32 /path/to/Arduino-Code
arduino-cli upload -p /dev/ttyUSB0 --fqbn esp32:esp32:esp32 /path/to/Arduino-Code
```

## How It Works

### Communication Protocol
- **Baud Rate:** 1,000,000 (1 Mbps)
- **Protocol:** Feetech serial bus protocol
- **Library:** SCServo (SCSCL class for SCS series servos)

### Position Mapping
The SCS0009 has a position range of 0-1023 for approximately 300° of rotation:

| Degrees | Position Value |
|---------|----------------|
| 0°      | 0              |
| 90°     | 307            |
| 180°    | 614            |
| 300°    | 1023           |

**Formula:** `position = degrees × (1023 / 300)`

### Code Explanation

#### Initialization
```cpp
Serial1.begin(SERVO_BAUD, SERIAL_8N1, SERVO_RX, SERVO_TX);
sc.pSerial = &Serial1;
```
Sets up hardware serial on GPIO 26/27 at 1 Mbps.

#### Setting Servo Mode
```cpp
sc.unLockEprom(SERVO_ID);      // Unlock EEPROM for writing
sc.writeByte(SERVO_ID, 33, 0); // Register 33 = mode (0 = position mode)
sc.LockEprom(SERVO_ID);        // Lock EEPROM to save
```
The servo must be in **position mode (0)** for position control. Mode 1 is motor/wheel mode.

#### Moving the Servo
```cpp
sc.WritePos(SERVO_ID, position, time_ms, speed);
```
- `SERVO_ID`: Servo address (default: 1)
- `position`: Target position (0-1023)
- `time_ms`: Time to complete move in milliseconds
- `speed`: Movement speed (higher = faster)

### Key Parameters

| Parameter    | Value | Description                    |
|--------------|-------|--------------------------------|
| SERVO_ID     | 1     | Servo bus address              |
| SERVO_BAUD   | 1000000 | Communication speed          |
| POS_0_DEG    | 0     | Position for 0 degrees         |
| POS_180_DEG  | 614   | Position for 180 degrees       |
| MOVE_TIME    | 1000  | Move duration in ms            |
| MOVE_SPEED   | 500   | Movement speed                 |

## Customization

### Change Angle Range
Edit these defines to adjust the sweep range:
```cpp
#define POS_0_DEG 0      // Start position
#define POS_180_DEG 614  // End position
```

### Adjust Speed
- Increase `MOVE_SPEED` for faster movement
- Decrease `MOVE_TIME` for quicker transitions

### Control Multiple Servos
Each servo needs a unique ID. Use Feetech's debug software to change servo IDs, then:
```cpp
sc.WritePos(1, position, time, speed);  // Servo 1
sc.WritePos(2, position, time, speed);  // Servo 2
```

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Servo not responding | Check wiring, ensure 5V power supply connected |
| Erratic movement | Verify baud rate is 1000000 |
| Position not accurate | Ensure servo is in position mode (register 33 = 0) |
| Servo stuck | Power cycle the servo |

## Serial Monitor
Open at 115200 baud to see debug output:
```bash
# Linux
stty -F /dev/ttyUSB0 115200 && cat /dev/ttyUSB0

# Or use Arduino IDE Serial Monitor
```

## Resources
- [SCServo Library](https://github.com/ftfuntjh/SCServo)
- [SCS0009 Datasheet](https://www.feetechrc.com/product/serial-bus-servo/scs0009.html)
