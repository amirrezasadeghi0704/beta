#ifndef SARATECH_H
#define SARATECH_H

#include <Arduino.h>
#include <Wire.h>

class Saratech {
public:
    Saratech(HardwareSerial &serialPort,
             TwoWire *wire = &Wire,
             uint8_t address = 0x10);

    void begin(uint32_t baud = 115200,
               int8_t directionPin = -1,
               uint8_t txLevel = HIGH,
               TwoWire *wire = &Wire,
               uint8_t address = 0x10);

    // Read the TDAxis12 angle in degrees.
    float read();

    bool setMotorID(uint8_t previousID, uint8_t newID);
    void setID(uint8_t newID);

    void setMotorIDs(uint8_t id0, uint8_t id1,
                     uint8_t id2, uint8_t id3);

    // Set the raw angle field sent in each GTD35 motor packet.
    void setAngle(uint16_t angle);
    void setEnabled(bool enabled);
    void setResetEncoder(bool reset);

    // Read TDAxis12 and add its angle to all four motor speed commands.
    bool motor(int16_t v0, int16_t v1, int16_t v2, int16_t v3);

    static uint8_t checksum(const uint8_t *data, size_t length);

private:
    uint8_t _addr;
    TwoWire *_wire;
    HardwareSerial &_serial;

    int8_t _directionPin;
    uint8_t _txLevel;
    uint8_t _motorIDs[4];

    uint16_t _angle;
    bool _enabled;
    bool _resetEncoder;

    void sendFrame(const uint8_t *data, size_t length);
};

#endif
