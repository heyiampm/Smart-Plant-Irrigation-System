/*
 * Project: Smart Irrigation with Traffic Light Feedback
 * Features: 
 * - Red LED & Pump ON when Dry
 * - Green LED when Moisture is Perfect
 * - Yellow LED when Over-wet
 */

// Pin Definitions
const int sensorPin = A0;
const int redLed    = 12;
const int yellowLed = 11;
const int greenLed  = 10;
const int pumpPin   = 7;

// Thresholds (Adjust based on your soil test)
const int dryThreshold = 800;   // Higher value means drier soil
const int wetThreshold = 400;   // Lower value means wetter soil

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(pumpPin, OUTPUT);
  
  // Ensure pump is OFF at start
  digitalWrite(pumpPin, LOW); 
  
  Serial.begin(9600);
  Serial.println("System Initialized...");
}

void loop() {
  int moistureValue = analogRead(sensorPin);
  
  Serial.print("Moisture Level: ");
  Serial.println(moistureValue);

  // Reset all LEDs
  digitalWrite(redLed, LOW);
  digitalWrite(yellowLed, LOW);
  digitalWrite(greenLed, LOW);

  // Logic for Traffic Light and Pump
  if (moistureValue > dryThreshold) {
    // DRY CONDITION
    digitalWrite(redLed, HIGH);
    digitalWrite(pumpPin, HIGH); // Turn ON Pump
    Serial.println("Status: DRY - Pump ON");
  } 
  else if (moistureValue < wetThreshold) {
    // OVER-WET CONDITION
    digitalWrite(yellowLed, HIGH);
    digitalWrite(pumpPin, LOW);  // Keep Pump OFF
    Serial.println("Status: TOO WET");
  } 
  else {
    // PERFECT CONDITION
    digitalWrite(greenLed, HIGH);
    digitalWrite(pumpPin, LOW);  // Keep Pump OFF
    Serial.println("Status: PERFECT");
  }

  delay(1000); // Wait for 1 second before next reading
}