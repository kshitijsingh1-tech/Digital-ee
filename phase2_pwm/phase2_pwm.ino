/**
 * Smart Home Automation - Phase 2+ (PIR Gated Logic)
 * 
 * Hierarchy:
 * 1. The Sensor (Physical/Virtual) is the MASTER GATE.
 * 2. Sliders set the "Armed" intensity but do not turn anything on by themselves.
 */

// Pin Definitions
const int FAN_PWM = 3;
const int LIGHT_PWM = 5;

// Configuration
const unsigned long TIMEOUT_MS = 2000;       
const unsigned long FAN_START_DELAY = 2000;  

// State Variables
bool motionActive = false;   // True if logic considers a person present
bool virtualPirState = false; 

// User Configured Intensity (The "Armed" levels)
int userLightLevel = 255; 
int userFanLevel = 255;

// Working Variables
unsigned long lastMotionTime = 0;
unsigned long pirHighStartTime = 0;
bool fanIsPending = false;   

void setup() {
  Serial.begin(9600);
  pinMode(FAN_PWM, OUTPUT);
  pinMode(LIGHT_PWM, OUTPUT);

  analogWrite(FAN_PWM, 0);
  analogWrite(LIGHT_PWM, 0);
  
  pinMode(13, OUTPUT);
  Serial.println("STATUS:FIRMWARE_READY");
}

void loop() {
  digitalWrite(13, (millis() / 500) % 2);
  handleSerialInput();

  // 1. Master Logic Gate (100% Virtual)
  bool presenceDetected = virtualPirState;

  // 2. The Gated Logic Engine
  processGatedLogic(presenceDetected);

  // 3. Update Hardware Outcomes
  updateHardware();

  // 4. Status to Dashboard
  sendStatusUpdates(presenceDetected);
  
  delay(50); 
}

void processGatedLogic(bool presenceDetected) {
  if (presenceDetected) {
    if (!motionActive) {
      motionActive = true;
    }
    
    // Fan Delay Logic
    if (!fanIsPending && !isFanOn()) {
      pirHighStartTime = millis();
      fanIsPending = true;
    } else if (fanIsPending) {
      if (millis() - pirHighStartTime >= FAN_START_DELAY) {
        fanIsPending = false;
      }
    }
    
    lastMotionTime = millis();
  } else {
    // No one detected
    fanIsPending = false;
    if (motionActive && (millis() - lastMotionTime >= TIMEOUT_MS)) {
      motionActive = false;
    }
  }
}

bool isFanOn() {
  // Logic check: Is the fan already triggered/running?
  return (motionActive && !fanIsPending);
}

void updateHardware() {
  if (motionActive) {
    analogWrite(LIGHT_PWM, userLightLevel);
    if (!fanIsPending) {
      analogWrite(FAN_PWM, userFanLevel);
    } else {
      analogWrite(FAN_PWM, 0);
    }
  } else {
    analogWrite(LIGHT_PWM, 0);
    analogWrite(FAN_PWM, 0);
  }
}

void sendStatusUpdates(bool presenceDetected) {
  static bool lastReportedPir = false;
  if (presenceDetected != lastReportedPir) {
    Serial.print("MOTION:");
    Serial.println(presenceDetected ? "1" : "0");
    lastReportedPir = presenceDetected;
  }
  
  static unsigned long lastAlive = 0;
  if (millis() - lastAlive > 2000) {
    Serial.println("ALIVE:.");
    lastAlive = millis();
  }
}

void handleSerialInput() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() == 0) return;

    char type = input[0];
    String valStr = input.substring(1);

    switch (type) {
      case 'L': 
        userLightLevel = valStr.toInt();
        break;
      case 'F': 
        userFanLevel = valStr.toInt();
        break;
      case 'S': 
        virtualPirState = (valStr == "1");
        break;
    }
    Serial.print("ACK:");
    Serial.println(input);
  }
}
