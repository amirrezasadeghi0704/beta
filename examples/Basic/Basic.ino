#include <Arduino.h>
#include <Wire.h>
#include <TDAxis12.h>
#include <GTD35.h>

// STM32 I2C2 configuration from the TDAxis12 example.
TwoWire i2c(2, I2C_FAST_MODE);

// TDAxis12 sensor: I2C address 0x10.
TDAxis12 gyro(&i2c, 0x10);

// GTD35 motor driver: RS485 converter connected to Serial1.
GTD35 driver(Serial1);

// Set to 1 to run the motor test.
// Keep it at 0 for sensor and communication testing.
#define MOTOR_TEST 0

void setup() {
    Serial.begin(115200);

    // Start the I2C bus.
    i2c.begin();

    // Start GTD35 UART communication.
    driver.begin(115200);

    // Send a stop command when the example starts.
    driver.motor(0, 0, 0, 0);

    delay(200);
}

void loop() {
    // Read the angle from the TDAxis12 sensor.
    float angle = gyro.read();

    Serial.print("Angle: ");
    Serial.println(angle);

#if MOTOR_TEST
    // Test all four motors in the same direction.
    // Lift the robot wheels before enabling this test.
    driver.motor(100, 100, 100, 100);
    delay(1000);

    // Stop all four motors.
    driver.motor(0, 0, 0, 0);
    delay(1000);

    // Reverse all four motors.
    driver.motor(-100, -100, -100, -100);
    delay(1000);

    // Stop all four motors again.
    driver.motor(0, 0, 0, 0);
    delay(1000);
#else
    delay(100);
#endif
}
