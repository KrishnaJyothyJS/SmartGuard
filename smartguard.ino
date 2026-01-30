#include <Servo.h>

// Pin Definitions
const int coSensorPin = A0;    // CO sensor connected to analog pin A0
const int smokeSensorPin = A1; // Smoke sensor connected to analog pin A1
const int ledPin1 = 13;        // LED1 (CO) connected to pin 13
const int ledPin2 = 12;        // LED2 (Smoke) connected to pin 12
const int buzzerPin = 11;      // Buzzer connected to pin 11      
const int servoPin = 9;        // Servo motor connected to pin 9
const int alcoholSensorPin = A2; // Alcohol sensor connected to pin A2 (Analog input)

// Thresholds for CO and Smoke
int coThreshold = 500;    // CO threshold for detection (tune as needed)
int smokeThreshold = 10000; // Smoke threshold for detection (tune as needed)
int alcoholThreshold = 600; // Alcohol threshold (adjust to the sensitivity of your sensor)

// Servo Motor
Servo servoMotor; // Create a Servo object

unsigned long previousMillis = 0; // Variable for timing (non-blocking)
bool alcoholDetected = false;  // Flag for alcohol detection state
unsigned long alcoholDetectionDuration = 5000; // 5 seconds for alcohol detection warning
unsigned long coSmokeDetectionDuration = 5000; // 5 seconds for CO or smoke detection warning

void setup() {
  // Pin Modes
  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  
  servoMotor.attach(servoPin); // Attach the servo motor to the specified pin
  Serial.begin(9600);  // Start serial communication for debugging

  // Perform sensor warm-up period (if needed)
  delay(2000);  // Wait for 2 seconds to allow sensor stabilization
  Serial.println("System is warming up...");
}

void loop() {
  unsigned long currentMillis = millis();

  // Read CO, Smoke, and Alcohol Levels
  int coLevel = analogRead(coSensorPin);  // Read CO sensor value
  int smokeLevel = analogRead(smokeSensorPin); // Read Smoke sensor value
  int alcoholReading = analogRead(alcoholSensorPin); // Read alcohol sensor value

  alcoholDetected = (alcoholReading > alcoholThreshold); // Check for alcohol detection

  // Print sensor values for debugging (Optional)
  Serial.print("CO Level: ");
  Serial.println(coLevel);
  Serial.print("Smoke Level: ");
  Serial.println(smokeLevel);
  Serial.print("Alcohol Sensor Value: ");
  Serial.println(alcoholReading);

  // Alcohol Detection
  if (alcoholDetected) {
    if (currentMillis - previousMillis >= alcoholDetectionDuration) {
      // Alcohol detection warning for 5 seconds
      previousMillis = currentMillis;
      digitalWrite(buzzerPin, HIGH);  // Buzzer on
      digitalWrite(ledPin1, HIGH);    // Blink LED1 for alcohol

      // Turn off buzzer and LED after 5 seconds
      delay(5000);  // Simple delay to keep it on for 5 seconds
      digitalWrite(buzzerPin, LOW);
      digitalWrite(ledPin1, LOW);
      servoMotor.write(0);  // Simulate car not starting by stopping the servo
      Serial.println("Alcohol detected! Car will not start.");
    }
  } 
  // CO or Smoke Detection
  else if (coLevel > coThreshold || smokeLevel > smokeThreshold) {
    if (currentMillis - previousMillis >= coSmokeDetectionDuration) {
      // CO or Smoke detection warning for 5 seconds
      previousMillis = currentMillis;
      digitalWrite(buzzerPin, HIGH);  // Buzzer on

      if (coLevel > coThreshold) {
        digitalWrite(ledPin1, HIGH);  // Turn on CO LED
      }
      if (smokeLevel > smokeThreshold) {
        digitalWrite(ledPin2, HIGH);  // Turn on Smoke LED
      }

      // Rotate the servo to indicate danger
      servoMotor.write(180);  // Move servo to 180 degrees
      delay(200); // Delay for servo movement
      servoMotor.write(0);    // Move servo back to 0 degrees
      delay(200); // Delay for servo movement

      // Turn off buzzer and LEDs after 5 seconds
      delay(5000);
      digitalWrite(buzzerPin, LOW);
      digitalWrite(ledPin1, LOW);
      digitalWrite(ledPin2, LOW);
    }
  } 
  // Normal operation (No alcohol, CO, or smoke detected)
  else {
    // Simulate "car on" state when no alcohol detected
    servoMotor.write(90); // Simulate car started (servo moves)
    Serial.println("Car is starting.");
  }

  // Delay for 1 second before checking again (adjust for performance)
  delay(1000);
}