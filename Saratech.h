#ifndef SARATECH_H
#define SARATECH_H

#include <Arduino.h>
#include <Wire.h>

/*
 * Saratech motor driver and TDAxis12 reader.
 *
 * The declarations in this file match the implementations in asli.cpp.
 */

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

    float read();

    bool setMotorID(uint8_t previousID, uint8_t newID);
    void setID(uint8_t newID);

    void setMotorIDs(uint8_t id0, uint8_t id1,
                     uint8_t id2, uint8_t id3);

    void setAngle(uint16_t angle);
    void setEnabled(bool enabled);
    void setResetEncoder(bool reset);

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

#endif // SARATECH_H
