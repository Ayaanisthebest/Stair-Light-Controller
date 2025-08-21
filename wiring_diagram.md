# 🔌 Wiring Diagram

## System Overview

This diagram shows how to connect all components for the stair lighting system.

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                           STAIR LIGHTING SYSTEM                            │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐
│   ENTRANCE      │    │   MAIN ARDUINO  │    │     EXIT        │
│   SENSOR       │    │   (ESP32/ESP8266)│    │   SENSOR       │
│   HC-SR04      │    │                 │    │   HC-SR04      │
└─────────────────┘    └─────────────────┘    └─────────────────┘
         │                       │                       │
         │                       │                       │
    ┌────▼────┐            ┌─────▼─────┐            ┌────▼────┐
    │   VCC   │────────────│    5V     │────────────│   VCC   │
    │   GND   │────────────│   GND     │────────────│   GND   │
    │  TRIG   │────────────│   Pin 10  │────────────│  TRIG   │
    │  ECHO   │────────────│   Pin 11  │────────────│  ECHO   │
    └─────────┘            └───────────┘            └─────────┘
                                    │
                                    │ WiFi
                                    ▼
                            ┌─────────────┐
                            │   ROUTER    │
                            │   (WiFi)    │
                            └─────────────┘
                                    │
                                    │ WiFi
                                    ▼
    ┌─────────────────────────────────────────────────────────────────┐
    │                        WLED CONTROLLERS                        │
    └─────────────────────────────────────────────────────────────────┘
                                    │
                            ┌───────▼───────┐
                            │  WLED LEFT    │
                            │  CONTROLLER   │
                            │  (ESP8266)    │
                            └───────────────┘
                                    │
                            ┌───────▼───────┐
                            │   LEFT SIDE   │
                            │   LED STRIP   │
                            │   (WS2812B)   │
                            └───────────────┘
                                    │
                            ┌───────▼───────┐
                            │   5V POWER    │
                            │   SUPPLY      │
                            │   (10A+)      │
                            └───────────────┘
                                    │
                            ┌───────▼───────┐
                            │  WLED RIGHT   │
                            │  CONTROLLER   │
                            │  (ESP8266)    │
                            └───────────────┘
                                    │
                            ┌───────▼───────┐
                            │  RIGHT SIDE   │
                            │   LED STRIP   │
                            │   (WS2812B)   │
                            └───────────────┘
```

## Detailed Pin Connections

### Main Arduino (ESP32/ESP8266)

| Pin | Connection | Description |
|-----|------------|-------------|
| 5V  | VCC from both sensors | Power for ultrasonic sensors |
| GND | GND from both sensors | Common ground |
| Pin 10 | TRIG from entrance sensor | Trigger signal for entrance sensor |
| Pin 11 | ECHO from entrance sensor | Echo signal from entrance sensor |
| Pin 9  | TRIG from exit sensor | Trigger signal for exit sensor |
| Pin 8  | ECHO from exit sensor | Echo signal from exit sensor |

### Ultrasonic Sensors (HC-SR04)

#### Entrance Sensor
- **VCC** → Arduino 5V
- **GND** → Arduino GND
- **TRIG** → Arduino Pin 10
- **ECHO** → Arduino Pin 11

#### Exit Sensor
- **VCC** → Arduino 5V
- **GND** → Arduino GND
- **TRIG** → Arduino Pin 9
- **ECHO** → Arduino Pin 8

### WLED Controllers

#### Left Side Controller
- **Power**: 5V via USB or external supply
- **WiFi**: Connects to your home network
- **Data Out**: Connected to left LED strip data line
- **IP Address**: Configured as `192.168.1.100` (or your preferred IP)

#### Right Side Controller
- **Power**: 5V via USB or external supply
- **WiFi**: Connects to your home network
- **Data Out**: Connected to right LED strip data line
- **IP Address**: Configured as `192.168.1.101` (or your preferred IP)

### LED Strips

#### Left Side Strip
- **VCC** → 5V Power Supply positive
- **GND** → 5V Power Supply negative
- **Data** → Left WLED controller data pin

#### Right Side Strip
- **VCC** → 5V Power Supply positive
- **GND** → 5V Power Supply negative
- **Data** → Right WLED controller data pin

## Power Requirements

### Main Arduino
- **Voltage**: 5V via USB or external supply
- **Current**: ~100mA (minimal power draw)

### Ultrasonic Sensors
- **Voltage**: 5V (supplied by main Arduino)
- **Current**: ~15mA each (30mA total)

### LED Strips
- **Voltage**: 5V
- **Current**: Depends on LED count and brightness
  - 60 LEDs/meter: ~60mA per meter at full brightness
  - 5-meter strips: ~300mA each at full brightness
  - **Total**: 600mA+ for both strips

### WLED Controllers
- **Voltage**: 5V via USB or external supply
- **Current**: ~100mA each (200mA total)

### Total System Power
- **Minimum**: 1A power supply
- **Recommended**: 10A power supply for LED strips
- **Main Arduino**: Separate 5V supply via USB

## Installation Tips

1. **Cable Management**: Use cable ties or raceways to keep wires organized
2. **Power Distribution**: Ensure adequate power supply capacity for LED strips
3. **WiFi Signal**: Position WLED controllers for good WiFi reception
4. **Sensor Positioning**: Mount sensors securely with clear line-of-sight
5. **Waterproofing**: Use waterproof enclosures if installing outdoors or in damp areas

## Troubleshooting Connections

### Common Issues
1. **Sensors not responding**: Check VCC and GND connections
2. **LED strips not lighting**: Verify power supply capacity and data connections
3. **WiFi connection problems**: Check router signal strength and credentials
4. **Intermittent operation**: Ensure all connections are secure and not loose

### Testing Steps
1. Test ultrasonic sensors individually with Serial Monitor
2. Verify WiFi connection and IP addresses
3. Test WLED controllers independently
4. Check LED strip power and data connections
5. Monitor system operation with Serial output
