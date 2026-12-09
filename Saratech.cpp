#include "Saratech.h"
#include <math.h>

float Saratech::read() {
    _wire->beginTransmission(_addr);
    _wire->write(4);
    _wire->endTransmission();
    _wire->requestFrom(_addr, 18);

    uint8_t data[18];
    for (int i = 0; i < 18; i++) {
        data[i] = _wire->read();
    }

    int16_t z = (int16_t)data[0] << 8 | data[1];
    float angle = z / 100.0f;
    return -angle;
}

Saratech::Saratech(HardwareSerial &serialPort, TwoWire *wire, uint8_t address)
    : _addr(address),
      _wire(wire),
      _serial(serialPort),
      _directionPin(-1),
      _txLevel(HIGH),
      _angle(4000),
      _enabled(true),
      _resetEncoder(false) {
    _motorIDs[0] = 0;
    _motorIDs[1] = 1;
    _motorIDs[2] = 2;
    _motorIDs[3] = 3;
}

void Saratech::begin(uint32_t baud, int8_t directionPin, uint8_t txLevel,
                     TwoWire *wire, uint8_t address) {
    _directionPin = directionPin;
    _txLevel = txLevel;
    _wire = wire;
    _addr = address;

    if (_directionPin >= 0) {
        pinMode(_directionPin, OUTPUT);
        digitalWrite(_directionPin, !_txLevel);
    }

    _serial.begin(baud);
}

uint8_t Saratech::checksum(const uint8_t *data, size_t length) {
    uint8_t result = 0;
    for (size_t i = 0; i < length; ++i) {
        result ^= data[i];
    }
    return result;
}

void Saratech::sendFrame(const uint8_t *data, size_t length) {
    if (_directionPin >= 0) {
        digitalWrite(_directionPin, _txLevel);
        delayMicroseconds(2);
    }

    _serial.write(data, length);
    _serial.flush();

    if (_directionPin >= 0) {
        delayMicroseconds(2);
        digitalWrite(_directionPin, !_txLevel);
    }
}

bool Saratech::setMotorID(uint8_t previousID, uint8_t newID) {
    uint8_t frame[7] = {
        0xAA,
        0xAA,
        0x00,
        previousID,
        0x11,
        newID,
        0x00
    };

    frame[6] = checksum(&frame[2], 4);
    sendFrame(frame, sizeof(frame));
    return true;
}

void Saratech::setID(uint8_t newID) {
    for (uint16_t previousID = 0; previousID < 255; ++previousID) {
        if (previousID == newID) {
            continue;
        }

        setMotorID((uint8_t)previousID, newID);
        delay(5);
    }
}

void Saratech::setMotorIDs(uint8_t id0, uint8_t id1,
                           uint8_t id2, uint8_t id3) {
    _motorIDs[0] = id0;
    _motorIDs[1] = id1;
    _motorIDs[2] = id2;
    _motorIDs[3] = id3;
}

void Saratech::setAngle(uint16_t angle) {
    _angle = angle;
}

void Saratech::setEnabled(bool enabled) {
    _enabled = enabled;
}

void Saratech::setResetEncoder(bool reset) {
    _resetEncoder = reset;
}

bool Saratech::motor(int16_t v0, int16_t v1, int16_t v2, int16_t v3) {
    const int16_t requestedSpeeds[4] = {v0, v1, v2, v3};
    int16_t correctedSpeeds[4];

    // Keep an all-zero command as a real stop command.
    const bool stopCommand =
        (v0 == 0) && (v1 == 0) && (v2 == 0) && (v3 == 0);

    // Read TDAxis12 once and add its angle to all four active motor commands.
    const float angleCorrection = stopCommand ? 0.0f : read();

    for (uint8_t i = 0; i < 4; ++i) {
        float corrected = (float)requestedSpeeds[i] + angleCorrection;

        // Keep the result inside the signed 16-bit motor command range.
        if (corrected > 32767.0f) {
            corrected = 32767.0f;
        } else if (corrected < -32768.0f) {
            corrected = -32768.0f;
        }

        correctedSpeeds[i] = (int16_t)lroundf(corrected);
    }

    uint8_t frame[2 + 1 + 4 + (4 * 5) + 1];
    size_t pos = 0;

    frame[pos++] = 0xAA;
    frame[pos++] = 0xAA;
    frame[pos++] = 4;

    for (uint8_t i = 0; i < 4; ++i) {
        frame[pos++] = _motorIDs[i];
    }

    const uint8_t control =
        (_enabled ? 0x0F : 0x00) |
        (_resetEncoder ? 0xF0 : 0x00);

    for (uint8_t i = 0; i < 4; ++i) {
        const uint16_t speedBits = (uint16_t)correctedSpeeds[i];

        frame[pos++] = control;
        frame[pos++] = (uint8_t)((speedBits >> 8) & 0xFF);
        frame[pos++] = (uint8_t)(speedBits & 0xFF);
        frame[pos++] = (uint8_t)((_angle >> 8) & 0xFF);
        frame[pos++] = (uint8_t)(_angle & 0xFF);
    }

    frame[pos] = checksum(&frame[2], pos - 2);
    ++pos;

    sendFrame(frame, pos);
    return true;
}
