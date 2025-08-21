/*
  Basic Configuration Example for Stair Light Controller
  This is a simplified configuration for first-time users
*/

#ifndef BASIC_CONFIG_H
#define BASIC_CONFIG_H

// ============================================================================
// WiFi Configuration - UPDATE THESE WITH YOUR NETWORK DETAILS
// ============================================================================
const char* WIFI_SSID = "MyWiFiNetwork";           // Your WiFi network name
const char* WIFI_PASSWORD = "MyWiFiPassword";       // Your WiFi password

// ============================================================================
// WLED Controller IP Addresses - UPDATE THESE AFTER SETTING UP WLED
// ============================================================================
const char* WLED_LEFT_IP = "192.168.1.100";         // Left side WLED controller
const char* WLED_RIGHT_IP = "192.168.1.101";        // Right side WLED controller

// ============================================================================
// Basic Settings - These can be left as default for first setup
// ============================================================================
const int DETECTION_DISTANCE = 100;                 // 100cm detection range
const int LIGHT_ON_TIME = 30000;                    // 30 seconds on time
const int LED_BRIGHTNESS = 255;                     // Full brightness

// ============================================================================
// Pin Configuration - Don't change unless you modify the wiring
// ============================================================================
const int TRIG_PIN_ENTRANCE = 10;                   // Entrance sensor trigger
const int ECHO_PIN_ENTRANCE = 11;                   // Entrance sensor echo
const int TRIG_PIN_EXIT = 9;                        // Exit sensor trigger
const int ECHO_PIN_EXIT = 8;                        // Exit sensor echo

#endif // BASIC_CONFIG_H
