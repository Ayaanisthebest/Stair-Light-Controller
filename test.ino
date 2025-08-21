/*
  Stair Lighting System with WLED Addressable RGB LEDs
  Controls LED strips on both sides of stairs using WLED
  Creates moving light patterns that flow from the motion sensor that was triggered
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// WiFi Configuration
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// WLED Configuration
const char* wledLeftIP = "192.168.1.100";   // IP address of left side WLED controller
const char* wledRightIP = "192.168.1.101";  // IP address of right side WLED controller
const int wledPort = 80;

// Pin definitions
const int TRIG_PIN_ENTRANCE = 10;    // Entrance ultrasonic sensor trigger
const int ECHO_PIN_ENTRANCE = 11;    // Entrance ultrasonic sensor echo
const int TRIG_PIN_EXIT = 9;         // Exit ultrasonic sensor trigger  
const int ECHO_PIN_EXIT = 8;         // Exit ultrasonic sensor echo

// Configuration
const int DETECTION_DISTANCE = 100;   // Distance in cm to trigger lights
const int LIGHT_ON_TIME = 30000;     // How long to keep lights on (30 seconds)
const int SENSOR_READ_INTERVAL = 100; // How often to read sensors (100ms)

// Variables
long durationEntrance, durationExit;
int distanceEntrance, distanceExit;
unsigned long lastSensorRead = 0;
unsigned long lightsTurnedOnAt = 0;
bool lightsAreOn = false;
int lastTriggeredSensor = 0; // 0 = none, 1 = entrance, 2 = exit

void setup() {
  // Initialize ultrasonic sensor pins
  pinMode(TRIG_PIN_ENTRANCE, OUTPUT);
  pinMode(ECHO_PIN_ENTRANCE, INPUT);
  pinMode(TRIG_PIN_EXIT, OUTPUT);
  pinMode(ECHO_PIN_EXIT, INPUT);
  
  // Initialize serial communication for debugging
  Serial.begin(9600);
  Serial.println("WLED Stair Lighting System Started");
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("WiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  
  // Turn off all lights initially
  turnOffAllLights();
  Serial.println("Waiting for movement...");
}

void loop() {
  unsigned long currentTime = millis();
  
  // Read sensors at regular intervals
  if (currentTime - lastSensorRead >= SENSOR_READ_INTERVAL) {
    readSensors();
    checkForMovement();
    lastSensorRead = currentTime;
  }
  
  // Check if lights should turn off
  if (lightsAreOn && (currentTime - lightsTurnedOnAt >= LIGHT_ON_TIME)) {
    turnOffAllLights();
  }
}

void readSensors() {
  // Read entrance sensor
  digitalWrite(TRIG_PIN_ENTRANCE, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN_ENTRANCE, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN_ENTRANCE, LOW);
  
  durationEntrance = pulseIn(ECHO_PIN_ENTRANCE, HIGH);
  distanceEntrance = durationEntrance * 0.034 / 2;
  
  // Read exit sensor
  digitalWrite(TRIG_PIN_EXIT, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN_EXIT, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN_EXIT, LOW);
  
  durationExit = pulseIn(ECHO_PIN_EXIT, HIGH);
  distanceExit = durationExit * 0.034 / 2;
  
  // Debug output
  Serial.print("Entrance: ");
  Serial.print(distanceEntrance);
  Serial.print("cm | Exit: ");
  Serial.print(distanceExit);
  Serial.println("cm");
}

void checkForMovement() {
  // Check entrance sensor
  if (distanceEntrance < DETECTION_DISTANCE) {
    if (!lightsAreOn || lastTriggeredSensor != 1) {
      triggerLightPattern(1); // Entrance sensor triggered
    }
    lightsTurnedOnAt = millis();
  }
  
  // Check exit sensor
  if (distanceExit < DETECTION_DISTANCE) {
    if (!lightsAreOn || lastTriggeredSensor != 2) {
      triggerLightPattern(2); // Exit sensor triggered
    }
    lightsTurnedOnAt = millis();
  }
}

void triggerLightPattern(int sensor) {
  lastTriggeredSensor = sensor;
  lightsAreOn = true;
  
  if (sensor == 1) {
    // Entrance sensor - create wave from bottom to top
    Serial.println("Entrance detected! Creating upward wave pattern");
    createUpwardWavePattern();
  } else {
    // Exit sensor - create wave from top to bottom
    Serial.println("Exit detected! Creating downward wave pattern");
    createDownwardWavePattern();
  }
}

void createUpwardWavePattern() {
  // Left side - wave from bottom to top
  String leftEffect = "{\"on\":true,\"bri\":255,\"seg\":[{\"id\":0,\"start\":0,\"stop\":300,\"col\":[[255,255,255],[0,255,255],[255,255,255]],\"fx\":1,\"sx\":200,\"ix\":128,\"pal\":0}]}";
  sendWLEDCommand(wledLeftIP, leftEffect);
  
  // Right side - wave from bottom to top
  String rightEffect = "{\"on\":true,\"bri\":255,\"seg\":[{\"id\":0,\"start\":0,\"stop\":300,\"col\":[[255,255,255],[0,255,255],[255,255,255]],\"fx\":1,\"sx\":200,\"ix\":128,\"pal\":0}]}";
  sendWLEDCommand(wledRightIP, rightEffect);
}

void createDownwardWavePattern() {
  // Left side - wave from top to bottom
  String leftEffect = "{\"on\":true,\"bri\":255,\"seg\":[{\"id\":0,\"start\":0,\"stop\":300,\"col\":[[255,255,255],[255,0,255],[255,255,255]],\"fx\":1,\"sx\":200,\"ix\":128,\"pal\":0}]}";
  sendWLEDCommand(wledLeftIP, leftEffect);
  
  // Right side - wave from top to bottom
  String rightEffect = "{\"on\":true,\"bri\":255,\"seg\":[{\"id\":0,\"start\":0,\"stop\":300,\"col\":[[255,0,255],[255,255,255],[255,0,255]],\"fx\":1,\"sx\":200,\"ix\":128,\"pal\":0}]}";
  sendWLEDCommand(wledRightIP, rightEffect);
}

void turnOffAllLights() {
  String offCommand = "{\"on\":false}";
  sendWLEDCommand(wledLeftIP, offCommand);
  sendWLEDCommand(wledRightIP, offCommand);
  lightsAreOn = false;
  lastTriggeredSensor = 0;
  Serial.println("All lights turned off");
}

void sendWLEDCommand(const char* wledIP, String jsonCommand) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "http://" + String(wledIP) + "/json/state";
    
    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    
    int httpResponseCode = http.POST(jsonCommand);
    
    if (httpResponseCode > 0) {
      Serial.print("HTTP Response code: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Error code: ");
      Serial.println(httpResponseCode);
    }
    
    http.end();
  } else {
    Serial.println("WiFi not connected!");
  }
}
