# 🚀 Stair Light Controller

A sophisticated Arduino-based stair lighting system that automatically illuminates stairs with dynamic RGB light patterns using WLED addressable LEDs and ultrasonic motion sensors.

## ✨ Features

- **Smart Motion Detection**: Dual ultrasonic sensors detect movement at both entrance and exit of stairs
- **Directional Light Patterns**: Creates flowing wave effects that match the direction of movement
- **WLED Integration**: Controls addressable RGB LED strips via WiFi-enabled WLED controllers
- **Automatic Operation**: Lights turn on automatically when motion is detected and off after a set time
- **Customizable Effects**: Adjustable colors, timing, and detection sensitivity
- **Professional Aesthetics**: Transforms ordinary stairs into a futuristic, automated lighting experience

## 🎯 How It Works

The system uses two HC-SR04 ultrasonic sensors positioned at the top and bottom of your stairs. When someone approaches:

1. **Entrance Sensor (Bottom)**: Triggers an upward-flowing light wave from bottom to top
2. **Exit Sensor (Top)**: Triggers a downward-flowing light wave from top to bottom
3. **Automatic Shutoff**: Lights automatically turn off after 30 seconds of no movement
4. **Directional Response**: The light pattern always flows in the direction of the detected movement

## 🛠️ Hardware Requirements

### Core Components
- **Arduino Board**: ESP32 or ESP8266 (WiFi-enabled)
- **Ultrasonic Sensors**: 2x HC-SR04 modules
- **LED Strips**: Addressable RGB LED strips (WS2812B recommended)
- **WLED Controllers**: 2x ESP8266/ESP32 boards running WLED firmware
- **Power Supply**: 5V power supply for LED strips
- **Jumper Wires**: For connections

### Optional Enhancements
- **3D Printed Mounts**: For sensors and controllers
- **Cable Management**: Raceways or conduit for clean installation
- **Motion Sensors**: PIR sensors as alternative to ultrasonic

## 📋 Bill of Materials

| Component | Quantity | Approximate Cost |
|-----------|----------|------------------|
| ESP32 Development Board | 1 | $8-15 |
| HC-SR04 Ultrasonic Sensors | 2 | $4-8 |
| WS2812B LED Strips (5m) | 2 | $20-40 |
| ESP8266/ESP32 for WLED | 2 | $8-15 each |
| 5V Power Supply (10A) | 1 | $15-25 |
| Jumper Wires | 1 pack | $5-10 |
| **Total** | | **$70-130** |

## 🔧 Installation Guide

### Step 1: Hardware Setup

#### Ultrasonic Sensor Installation
1. Mount the entrance sensor at the bottom of the stairs
2. Mount the exit sensor at the top of the stairs
3. Ensure sensors have clear line-of-sight to detect movement
4. Connect sensors to Arduino:
   - VCC → 5V
   - GND → GND
   - Trig → Pin 10 (entrance) / Pin 9 (exit)
   - Echo → Pin 11 (entrance) / Pin 8 (exit)

#### LED Strip Installation
1. Mount LED strips along both sides of the stairs
2. Ensure even spacing and secure mounting
3. Connect power supply to LED strips
4. Connect data lines to WLED controllers

### Step 2: WLED Setup

1. **Flash WLED Firmware**:
   - Download WLED firmware from [WLED GitHub](https://github.com/Aircoookie/WLED)
   - Flash to ESP8266/ESP32 boards using Arduino IDE or ESPHome

2. **Configure WLED**:
   - Connect to WLED WiFi access point
   - Set up your home WiFi network
   - Note the IP addresses of both controllers
   - Configure LED strip settings (number of LEDs, type, etc.)

### Step 3: Arduino Code Setup

1. **Install Required Libraries**:
   ```bash
   # In Arduino IDE Library Manager:
   - WiFi (included with ESP boards)
   - HTTPClient (included with ESP boards)
   - ArduinoJson (search and install)
   ```

2. **Configure Settings**:
   - Update WiFi credentials in the code
   - Set WLED controller IP addresses
   - Adjust detection distance and timing as needed

3. **Upload Code**:
   - Connect ESP32/ESP8266 to computer
   - Select correct board and port
   - Upload the `stair_light_controller.ino` file

### Step 4: Testing and Calibration

1. **Test Motion Detection**:
   - Walk near each sensor to verify detection
   - Adjust `DETECTION_DISTANCE` if needed

2. **Test Light Patterns**:
   - Verify lights respond to each sensor
   - Check that patterns flow in correct directions

3. **Fine-tune Timing**:
   - Adjust `LIGHT_ON_TIME` for optimal experience
   - Test different `SENSOR_READ_INTERVAL` values

## ⚙️ Configuration

### Key Parameters

```cpp
// Detection sensitivity
const int DETECTION_DISTANCE = 100;   // Distance in cm to trigger lights

// Timing settings
const int LIGHT_ON_TIME = 30000;     // How long lights stay on (30 seconds)
const int SENSOR_READ_INTERVAL = 100; // Sensor check frequency (100ms)

// WiFi settings
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// WLED controller IPs
const char* wledLeftIP = "192.168.1.100";
const char* wledRightIP = "192.168.1.101";
```

### Customizing Light Effects

The system uses WLED's JSON API to control effects. You can modify:

- **Colors**: Change RGB values in the color arrays
- **Effect Speed**: Adjust the `sx` parameter
- **Effect Intensity**: Modify the `ix` parameter
- **Effect Type**: Change the `fx` parameter for different WLED effects

## 🔍 Troubleshooting

### Common Issues

1. **WiFi Connection Problems**:
   - Verify WiFi credentials
   - Check signal strength
   - Ensure ESP32/ESP8266 supports your WiFi frequency

2. **Motion Detection Issues**:
   - Check sensor connections
   - Verify power supply
   - Adjust detection distance
   - Clean sensor surfaces

3. **Light Control Problems**:
   - Verify WLED controller IP addresses
   - Check network connectivity
   - Ensure WLED controllers are powered and running

4. **LED Strip Issues**:
   - Verify power supply capacity
   - Check data line connections
   - Ensure correct LED count in WLED settings

### Debug Mode

The system includes comprehensive Serial output for debugging:
- Motion detection events
- WiFi connection status
- HTTP response codes
- System timing information

## 🚀 Advanced Features

### Future Enhancements

- **Mobile App Control**: Add smartphone app for manual control
- **Schedule Integration**: Automatic on/off based on time of day
- **Brightness Control**: Automatic brightness adjustment based on ambient light
- **Multi-Zone Support**: Control multiple stair sections independently
- **Voice Control**: Integration with Alexa/Google Home
- **Energy Monitoring**: Track power usage and efficiency

### Custom Patterns

Create your own light patterns by modifying the JSON commands:

```cpp
// Example: Rainbow wave effect
String rainbowEffect = "{\"on\":true,\"bri\":255,\"seg\":[{\"id\":0,\"start\":0,\"stop\":300,\"col\":[[255,0,0],[0,255,0],[0,0,255]],\"fx\":2,\"sx\":150,\"ix\":128,\"pal\":0}]}";
```

## 📚 Technical Details

### Architecture

- **Main Controller**: ESP32/ESP8266 running custom Arduino code
- **Communication**: HTTP REST API calls to WLED controllers
- **Sensors**: HC-SR04 ultrasonic distance sensors
- **Light Control**: WLED firmware on separate ESP boards
- **Network**: WiFi-based communication

### Power Requirements

- **Main Controller**: 5V via USB or external supply
- **Ultrasonic Sensors**: 5V (supplied by main controller)
- **LED Strips**: 5V, 10A+ power supply recommended
- **WLED Controllers**: 5V via USB or external supply

### Network Requirements

- **WiFi**: 2.4GHz or 5GHz network
- **IP Addresses**: Static IPs recommended for WLED controllers
- **Port**: HTTP port 80 (default)
- **Bandwidth**: Minimal (only control commands)

## 🤝 Contributing

We welcome contributions! Here's how you can help:

1. **Fork the repository**
2. **Create a feature branch**: `git checkout -b feature/amazing-feature`
3. **Commit your changes**: `git commit -m 'Add amazing feature'`
4. **Push to the branch**: `git push origin feature/amazing-feature`
5. **Open a Pull Request**

### Development Guidelines

- Follow Arduino coding standards
- Add comments for complex logic
- Test thoroughly before submitting
- Update documentation for new features

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- **WLED Project**: For the amazing LED control firmware
- **Arduino Community**: For continuous inspiration and support
- **Open Source Contributors**: For making this project possible

## 📞 Support

- **Issues**: Report bugs and request features on GitHub
- **Discussions**: Join the conversation in GitHub Discussions
- **Wiki**: Check the project wiki for additional documentation

---

**Made with ❤️ by the open source community**

*Transform your stairs into a magical, automated lighting experience!*
