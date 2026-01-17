#include <Arduino.h>

const int RELAY_PIN = 7;     // Connected to Relay
const int PIR_PIN = 2;       // Connected to PIR Sensor OUT
const long KEEP_ALIVE = 5000; // 10000 milliseconds = 10 seconds
const long MOTION_THRESHOLD = 300; // Require 300ms of continuous motion to trigger

unsigned long lastMotionTime = 0;
unsigned long motionStartTime = 0;
bool isLightOn = false;
bool motionConfirmed = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(PIR_PIN, INPUT);
  
  digitalWrite(RELAY_PIN, LOW); // Start OFF
  Serial.println("System Armed: Motion Detection Active");
}

void loop() {
  int motionDetected = digitalRead(PIR_PIN);

  // Debounce: Require continuous motion detection
  if (motionDetected == HIGH) {
    if (motionStartTime == 0) {
      motionStartTime = millis(); // Start tracking motion
    }
    
    // Only trigger if motion has been continuous for MOTION_THRESHOLD
    if ((millis() - motionStartTime >= MOTION_THRESHOLD) && !motionConfirmed) {
      motionConfirmed = true;
      lastMotionTime = millis();
      
      if (!isLightOn) {
        digitalWrite(RELAY_PIN, HIGH);
        isLightOn = true;
        Serial.println("Motion Confirmed -> Light ON");
      }
    } else if (motionConfirmed) {
      // Keep updating timer while motion continues
      lastMotionTime = millis();
    }
  } else {
    // Reset motion tracking if no motion detected
    motionStartTime = 0;
    motionConfirmed = false;
  }

  // 2. Check if time has expired
  // (Current Time - Last Motion Time > 10 seconds)
  if (isLightOn && (millis() - lastMotionTime > KEEP_ALIVE)) {
    digitalWrite(RELAY_PIN, LOW);
    isLightOn = false;
    Serial.println("No Motion -> Light OFF");
  }
}