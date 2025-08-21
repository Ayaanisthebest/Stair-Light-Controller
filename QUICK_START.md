# 🚀 Quick Start Guide

Get your stair lighting system up and running in 30 minutes!

## ⚡ What You'll Need

- ESP32 or ESP8266 board
- 2x HC-SR04 ultrasonic sensors
- 2x ESP8266/ESP32 boards for WLED
- 2x WS2812B LED strips (5m each recommended)
- 5V power supply (10A+)
- Jumper wires
- USB cables

## 🎯 Quick Setup Steps

### 1. Flash WLED Controllers (5 minutes)
1. Download [WLED firmware](https://github.com/Aircoookie/WLED)
2. Flash to both ESP boards using Arduino IDE
3. Connect to WLED WiFi access points
4. Set up your home WiFi network
5. Note the IP addresses of both controllers

### 2. Wire Up Hardware (10 minutes)
1. Connect ultrasonic sensors to main Arduino:
   - VCC → 5V, GND → GND
   - Entrance: Trig → Pin 10, Echo → Pin 11
   - Exit: Trig → Pin 9, Echo → Pin 8
2. Connect LED strips to WLED controllers
3. Connect power supply to LED strips

### 3. Configure Code (5 minutes)
1. Open `stair_light_controller.ino` in Arduino IDE
2. Update WiFi credentials
3. Set WLED controller IP addresses
4. Upload to your main Arduino board

### 4. Test & Enjoy (10 minutes)
1. Power on all components
2. Walk near sensors to test detection
3. Adjust detection distance if needed
4. Customize colors and effects

## 🔧 Essential Configuration

```cpp
// Update these values in the code:
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* wledLeftIP = "192.168.1.100";
const char* wledRightIP = "192.168.1.101";
```

## 📱 Test Your Setup

1. **Motion Detection**: Walk within 100cm of either sensor
2. **Light Patterns**: 
   - Entrance sensor → Upward flowing wave
   - Exit sensor → Downward flowing wave
3. **Auto-Off**: Lights turn off after 30 seconds

## 🎨 Customize Effects

### Change Colors
```cpp
// In createUpwardWavePattern() function:
const int UPWARD_COLOR[] = {255, 0, 0};  // Red wave
```

### Adjust Timing
```cpp
const int LIGHT_ON_TIME = 45000;        // 45 seconds
const int DETECTION_DISTANCE = 150;     // 150cm range
```

## 🆘 Common Issues

| Problem | Solution |
|---------|----------|
| WiFi won't connect | Check credentials and signal strength |
| Lights don't turn on | Verify WLED IP addresses |
| Sensors not responding | Check wiring and power |
| Lights flicker | Ensure adequate power supply |

## 📚 Next Steps

- Read the full [README.md](README.md) for detailed information
- Check [wiring_diagram.md](wiring_diagram.md) for visual guides
- Explore [examples/](examples/) for advanced configurations
- Join the community for support and ideas

## 🎉 You're Done!

Your stairs now have magical, automatic lighting! The system will:
- ✅ Detect movement automatically
- ✅ Create beautiful flowing light patterns
- ✅ Turn off when no one is around
- ✅ Save energy with smart timing

---

**Need help?** Check the [troubleshooting guide](docs/troubleshooting.md) or open an issue on GitHub.

**Want to contribute?** Fork the repository and submit a pull request!
