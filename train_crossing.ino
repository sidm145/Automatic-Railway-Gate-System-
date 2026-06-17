#include <Servo.h>

// --- Pin Definitions ---
const int trigPin = 5;
const int echoPin = 6;
const int servo1Pin = 3;  // Gate 1
const int servo2Pin = 10; // Gate 2
const int buzzerPin = 11;
const int ledPin = 12;

// --- System Parameters (Adjust these as needed) ---
const int detectionDistance = 15;      // Train detection distance in cm
const unsigned long clearDelay = 3000; // Time (ms) to wait after train passes before opening gates

// Servo Angles (Adjust based on how your servo arms are mounted)
const int gate1OpenAngle = 90;   // Vertical
const int gate1ClosedAngle = 0;  // Horizontal
const int gate2OpenAngle = 90;   
const int gate2ClosedAngle = 180; // Often mirrored (180) depending on mounting

// --- Objects & State Variables ---
Servo gate1;
Servo gate2;

bool trainDetected = false;
unsigned long lastDetectedTime = 0;
unsigned long lastAlertTime = 0;
bool alertState = false;

void setup() {
  Serial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  
  gate1.attach(servo1Pin);
  gate2.attach(servo2Pin);
  
  // Initialize gates to the OPEN position
  openGates();
}

void loop() {
  long distance = getDistance();
  
  // Print distance to Serial Monitor for debugging
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // --- 1. TRAIN DETECTION LOGIC ---
  // If an object is detected within the threshold distance
  if (distance > 0 && distance <= detectionDistance) {
    trainDetected = true;
    lastDetectedTime = millis(); // Constantly reset the timer while train is present
  } else {
    // If no train is seen, wait for the 'clearDelay' before deciding the track is empty.
    // This prevents gates from opening in the gaps between train cars.
    if (millis() - lastDetectedTime > clearDelay) {
      trainDetected = false;
    }
  }

  // --- 2. SYSTEM EXECUTION LOGIC ---
  if (trainDetected) {
    runWarningAlerts(); // Flash LED and sound Buzzer
    closeGates();       // Lower the gates
  } else {
    stopWarningAlerts(); // Turn off LED and Buzzer
    openGates();         // Raise the gates
  }
  
  delay(50); // Small delay to stabilize sensor readings
}

// Function to measure distance using the HC-SR04
long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout to prevent lag
  if (duration == 0) return 999; // Return large number if no echo (no object)
  
  return duration * 0.034 / 2; // Convert sound travel time to cm
}

void openGates() {
  gate1.write(gate1OpenAngle);
  gate2.write(gate2OpenAngle);
}

void closeGates() {
  gate1.write(gate1ClosedAngle);
  gate2.write(gate2ClosedAngle);
}

void runWarningAlerts() {
  // Toggle the LED and Buzzer every 500 milliseconds without using delay()
  if (millis() - lastAlertTime > 500) {
    lastAlertTime = millis();
    alertState = !alertState;
    
    digitalWrite(ledPin, alertState);
    
    if (alertState) {
      tone(buzzerPin, 1000); // Play 1000Hz frequency
    } else {
      noTone(buzzerPin);     // Silence
    }
  }
}

void stopWarningAlerts() {
  digitalWrite(ledPin, LOW);
  noTone(buzzerPin);
}
