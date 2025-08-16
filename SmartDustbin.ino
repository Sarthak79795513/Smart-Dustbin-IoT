// Smart Dustbin: Wet, Dry, Metal Waste Segregation
// Components: Arduino Uno, IR Sensor, Raindrop Sensor, Metal Sensor, Servo Motors

#include <Servo.h>

// Pin Configurations
int metalSensorPin = 2;
int irSensorPin    = 3;
int rainSensorPin  = A0;

Servo servo;  // For controlling waste segregation flap

void setup() {
  pinMode(metalSensorPin, INPUT);
  pinMode(irSensorPin, INPUT);
  pinMode(rainSensorPin, INPUT);

  servo.attach(9); // Servo motor pin
  servo.write(90); // Neutral position

  Serial.begin(9600);
}

void loop() {
  int metalVal = digitalRead(metalSensorPin);
  int irVal    = digitalRead(irSensorPin);
  int rainVal  = analogRead(rainSensorPin);

  // Check Metal Waste
  if (metalVal == HIGH) {
    Serial.println("Metal Waste Detected!");
    servo.write(0); // Move flap to metal compartment
    delay(2000);
    servo.write(90);
  }
  // Check Wet Waste (Moisture sensor threshold)
  else if (rainVal < 500) {
    Serial.println("Wet Waste Detected!");
    servo.write(45); // Move flap to wet compartment
    delay(2000);
    servo.write(90);
  }
  // Check Dry Waste (IR Sensor response)
  else if (irVal == HIGH) {
    Serial.println("Dry Waste Detected!");
    servo.write(135); // Move flap to dry compartment
    delay(2000);
    servo.write(90);
  }
  else {
    Serial.println("No Waste Detected");
  }

  delay(500);
}
