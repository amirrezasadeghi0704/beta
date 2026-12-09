#include <Wire.h>
#include <Saratech.h>

TwoWire i2c(2, I2C_FAST_MODE);
Saratech robot(Serial1, &i2c, 0x10);


void setup() {
    i2c.begin();
    robot.begin(115200, -1, HIGH, &i2c, 0x10);
}

void loop() {
    float a = robot.read;
    robot.motor(a*3,a*3,a*3,a*3);
}
