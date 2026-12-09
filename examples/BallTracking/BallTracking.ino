#include <Wire.h>
#include <Saratech.h>
#include <Adafruit_SH1106_STM32.h>

Adafruit_SH1106 display(-1);

TwoWire i2c(2, I2C_FAST_MODE);
Saratech robot(Serial1, &i2c, 0x10);

float gy;
int ball_x, ball_y, mx, my;
int shift;
float angle, xd, yd;

void read_MV() {
    i2c.requestFrom(0x42, 4);

    if (i2c.available() == 4) {
        uint8_t buffer[4];

        for (int i = 0; i < 4; i++) {
            buffer[i] = i2c.read();
        }

        ball_x = buffer[0] | (buffer[1] << 8);
        ball_y = buffer[2] | (buffer[3] << 8);

        if (ball_x == 0 && ball_y == 0) {
            ball_x = 0;
            ball_y = 0;
        } else {
            ball_x -= 160;
            ball_y -= 120;
        }
    }
}

// Saratech::motor() adds one fresh gyro reading to each motor command.
// Subtract 4 * gy here so the final command remains equivalent to
// the original GTD35 command: v - (gy * 3).
void motor(int v1, int v2, int v3, int v4) {
    robot.motor(
        (int16_t)(v1 - gy * 4),
        (int16_t)(v2 - gy * 4),
        (int16_t)(v3 - gy * 4),
        (int16_t)(v4 - gy * 4)
    );
}

void print() {
    display.clearDisplay();
    display.setCursor(0, 0);

    display.print("x :");
    display.println(xd);

    display.print("y :");
    display.println(yd);

    display.print("gy :");
    display.println(gy);

    display.print("angle:");
    display.println(angle);

    display.display();
}

void movexy(float vx, float vy) {
    motor(vy + vx, vy - vx, -vy - vx, -vy + vx);
}

void setup() {
    i2c.begin();

    robot.begin(115200, -1, HIGH, &i2c, 0x10);

    delay(200);

    display.begin(0x3c);
    display.setTextSize(2);
    display.setTextColor(WHITE);
}

float calc_shift(float a) {
    if (a > -15 && a < 15) return 0;
    if (a > 15 && a < 90) return 60;
    if (a < -15 && a > -90) return -60;
    if (a > 0) return 80;
    return -80;
}

void tabd() {
    xd = map(ball_x, -160, 160, -180, 180);
    yd = map(ball_y, -160, 160, -180, 180);

    angle = degrees(atan2(xd, yd));
    shift = calc_shift(angle);
}

void move(float angle) {
    tabd();

    float vx = sin(radians(shift) * 500);
    float vy = cos(radians(shift) * 500);

    movexy(-vx - xd, -vy - yd);
}

void loop() {
    read_MV();
    tabd();

    gy = robot.read();

    print();
    move(angle);
}
