/**
 * Smart Home Automation - Phase 1 (Relay Based)
 * 
 * Features:
 * - Detects motion using PIR sensor.
 * - Controls Fan and Light via relay modules.
 * - Simple ON/OFF logic with a 10-second timeout.
 */

// Pin Definitions
const int PIR_PIN = 2;       // Digital input from PIR sensor
const int FAN_RELAY = 8;     // Digital output to Fan relay
const int LIGHT_RELAY = 9;   // Digital output to Light relay

// Configuration
const unsigned long TIMEOUT_MS = 10000; // 10 seconds duration

// State Variables
unsigned long lastMotionTime = 0;
bool motionDetected = false;

void setup() {
  // Initialize Serial Monitor for debugging
  Serial.begin(9600);
  Serial.println("Smart Home Automation: Phase 1 Starting...");

  // Initialize Pins
  pinMode(PIR_PIN, INPUT);
  pinMode(FAN_RELAY, OUTPUT);
  pinMode(LIGHT_RELAY, OUTPUT);

  // Initial State: OFF 
  // (Note: Most relay modules are active-low. If your relay turns ON 
  // when you set it to LOW, adjust the digitalWrite logic below).
  digitalWrite(FAN_RELAY, LOW);
  digitalWrite(LIGHT_RELAY, LOW);
  
  Serial.println("System Ready. Waiting for motion...");
}

void loop() {
  // Read PIR sensor
  int pirState = digitalRead(PIR_PIN);

  if (pirState == HIGH) {
    // Motion detected
    if (!motionDetected) {
      Serial.println("--- Motion Detected! Turning ON Fan and Light ---");
      motionDetected = true;
      digitalWrite(FAN_RELAY, HIGH);
      digitalWrite(LIGHT_RELAY, HIGH);
    }
    // Reset the timer every time motion is confirmed
    lastMotionTime = millis();
  } else {
    // No motion currently
    if (motionDetected) {
      unsigned long elapsedTime = millis() - lastMotionTime;
      
      // Check if timeout has passed
      if (elapsedTime >= TIMEOUT_MS) {
        Serial.println("--- No Motion for 10s. Turning OFF System ---");
        motionDetected = false;
        digitalWrite(FAN_RELAY, LOW);
        digitalWrite(LIGHT_RELAY, LOW);
      }
    }
  }

  // Small delay for stability
  delay(100);
}
