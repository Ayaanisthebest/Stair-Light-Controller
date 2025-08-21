/*
  Configuration file for Stair Light Controller
  Modify these settings according to your setup
*/

#ifndef CONFIG_H
#define CONFIG_H

// ============================================================================
// WiFi Configuration
// ============================================================================
const char* WIFI_SSID = "YOUR_WIFI_SSID";           // Your WiFi network name
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";    // Your WiFi password

// ============================================================================
// WLED Controller Configuration
// ============================================================================
const char* WLED_LEFT_IP = "192.168.1.100";         // Left side WLED controller IP
const char* WLED_RIGHT_IP = "192.168.1.101";        // Right side WLED controller IP
const int WLED_PORT = 80;                           // WLED HTTP port (usually 80)

// ============================================================================
// Pin Configuration
// ============================================================================
const int TRIG_PIN_ENTRANCE = 10;                   // Entrance sensor trigger pin
const int ECHO_PIN_ENTRANCE = 11;                   // Entrance sensor echo pin
const int TRIG_PIN_EXIT = 9;                        // Exit sensor trigger pin
const int ECHO_PIN_EXIT = 8;                        // Exit sensor echo pin

// ============================================================================
// Detection Settings
// ============================================================================
const int DETECTION_DISTANCE = 100;                 // Distance in cm to trigger lights
const int SENSOR_READ_INTERVAL = 100;               // How often to read sensors (ms)

// ============================================================================
// Timing Configuration
// ============================================================================
const int LIGHT_ON_TIME = 30000;                    // How long lights stay on (ms)
const int LIGHT_FADE_TIME = 1000;                   // Fade in/out time (ms)

// ============================================================================
// Light Effect Configuration
// ============================================================================
const int LED_BRIGHTNESS = 255;                      // LED brightness (0-255)
const int WAVE_SPEED = 200;                         // Wave effect speed (0-255)
const int WAVE_INTENSITY = 128;                     // Wave effect intensity (0-255)

// ============================================================================
// Color Schemes
// ============================================================================
// Upward wave colors (entrance sensor)
const int UPWARD_COLOR_1[] = {255, 255, 255};       // White
const int UPWARD_COLOR_2[] = {0, 255, 255};         // Cyan
const int UPWARD_COLOR_3[] = {255, 255, 255};       // White

// Downward wave colors (exit sensor)
const int DOWNWARD_COLOR_1[] = {255, 255, 255};     // White
const int DOWNWARD_COLOR_2[] = {255, 0, 255};       // Magenta
const int DOWNWARD_COLOR_3[] = {255, 255, 255};     // White

// ============================================================================
// LED Strip Configuration
// ============================================================================
const int LED_COUNT_LEFT = 300;                      // Number of LEDs on left strip
const int LED_COUNT_RIGHT = 300;                     // Number of LEDs on right strip
const int LED_STRIP_TYPE = 0;                        // 0 = WS2812B, 1 = SK6812, etc.

// ============================================================================
// Debug Settings
// ============================================================================
const bool ENABLE_SERIAL_DEBUG = true;               // Enable Serial debug output
const bool ENABLE_WIFI_DEBUG = false;                // Enable WiFi status debugging
const int DEBUG_INTERVAL = 5000;                     // Debug output interval (ms)

// ============================================================================
// Advanced Settings
// ============================================================================
const bool ENABLE_AUTO_BRIGHTNESS = false;           // Enable automatic brightness adjustment
const int MIN_BRIGHTNESS = 50;                       // Minimum brightness level
const int MAX_BRIGHTNESS = 255;                      // Maximum brightness level
const bool ENABLE_MOTION_HISTORY = true;             // Track motion patterns
const int MOTION_HISTORY_SIZE = 10;                  // Number of motion events to remember

// ============================================================================
// Network Settings
// ============================================================================
const int WIFI_TIMEOUT = 10000;                      // WiFi connection timeout (ms)
const int HTTP_TIMEOUT = 5000;                       // HTTP request timeout (ms)
const int WIFI_RETRY_ATTEMPTS = 3;                   // Number of WiFi connection attempts

// ============================================================================
// Safety Settings
// ============================================================================
const bool ENABLE_SAFETY_TIMEOUT = true;             // Enable automatic shutdown for safety
const int MAX_CONTINUOUS_ON_TIME = 300000;           // Maximum time lights can stay on (5 min)
const bool ENABLE_TEMPERATURE_MONITORING = false;    // Monitor component temperatures
const int MAX_TEMPERATURE = 70;                      // Maximum safe temperature (°C)

#endif // CONFIG_H
