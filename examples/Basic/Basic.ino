#include <Arduino.h>
#include <Wire.h>
#include "Saratech.h"

// Use a board that has Serial1, such as Arduino Mega or STM32.
Saratech saratech(Serial1, &Wire, 0x10);

void setup() {
    Serial.begin(115200);
    Wire.begin();

    // Start the motor communication.
    // The direction pin is -1 because no RS485 direction pin is controlled here.
    saratech.begin(115200, -1, HIGH, &Wire, 0x10);

    // Set the angle value used in each motor command.
    saratech.setAngle(4000);

    // Keep motor outputs disabled in this basic test.
    saratech.setEnabled(false);

    Serial.println("Saratech example started.");
}

void loop() {
    // Read the angle from the sensor connected to I2C address 0x10.
    float angle = saratech.read();

    Serial.print("Angle: ");
    Serial.println(angle);

    // Motor test:
    // Enable motors only after you confirm the wiring and lift the robot wheels.
    //
    // saratech.setEnabled(true);
    // saratech.motor(100, 100, 100, 100);

    delay(500);
}
