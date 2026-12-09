#include <Arduino.h>
#include <Wire.h>
#include <Saratech.h>

// STM32 I2C2 configuration used by the TDAxis12 example.
TwoWire i2c(2, I2C_FAST_MODE);

// Saratech combines TDAxis12 and GTD35 functions.
Saratech robot(Serial1, &i2c, 0x10);

// Set to 1 to run the motor test.
#define MOTOR_TEST 0

void setup() {
    Serial.begin(115200);

    // Start the TDAxis12 I2C bus.
    i2c.begin();

    // Start the GTD35 UART connection.
    robot.begin(115200, -1, HIGH, &i2c, 0x10);

    // Send a stop command.
    robot.motor(0, 0, 0, 0);

    delay(200);
}

void loop() {
    // Read and display the TDAxis12 angle.
    float angle = robot.read();

    Serial.print("Angle: ");
    Serial.println(angle);

#if MOTOR_TEST
    // TDAxis12 angle is added to all four values inside motor().
    // Lift the robot wheels before enabling this test.
    robot.motor(100, 100, 100, 100);
    delay(1000);

    robot.motor(0, 0, 0, 0);
    delay(1000);

    robot.motor(-100, -100, -100, -100);
    delay(1000);

    robot.motor(0, 0, 0, 0);
    delay(1000);
#else
    delay(100);
#endif
}
