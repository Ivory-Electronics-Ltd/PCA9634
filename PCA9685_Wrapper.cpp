//
//    FILE: PCA9685_Wrapper.cpp
//  AUTHOR: Ivory Electronics Ltd
//    DATE: 2025-12-08
// PURPOSE: Implementation of PCA9685 wrapper for PCA9634 compatibility
//

#include "PCA9685_Wrapper.h"

PCA9685_Wrapper::PCA9685_Wrapper(const uint8_t deviceAddress, TwoWire *wire)
    : _pwm(Adafruit_PWMServoDriver(deviceAddress, *wire)),
      _address(deviceAddress),
      _wire(wire),
      _error(PCA963X_OK),
      _initialized(false)
{
}

bool PCA9685_Wrapper::begin(uint8_t mode1_mask, uint8_t mode2_mask)
{
    // Note: mode masks are ignored for PCA9685 (PCA9634 compatibility only)
    (void)mode1_mask;  // Suppress unused parameter warning
    (void)mode2_mask;

    // Initialize PCA9685
    _pwm.begin();

    // Set PWM frequency to 1000 Hz (matching PCA9634 typical usage)
    _pwm.setPWMFreq(1000);

    // Small delay for stabilization
    delay(10);

    // Test if device is connected
    if (isConnected())
    {
        _initialized = true;
        _error = PCA963X_OK;

        // Turn off all channels initially
        allOff();

        return true;
    }

    _initialized = false;
    _error = PCA963X_ERR_I2C;
    return false;
}

bool PCA9685_Wrapper::isConnected()
{
    // Try to communicate with device
    _wire->beginTransmission(_address);
    uint8_t error = _wire->endTransmission();

    return (error == 0);
}

uint8_t PCA9685_Wrapper::getAddress()
{
    return _address;
}

uint8_t PCA9685_Wrapper::channelCount()
{
    // Return 8 for PCA9634 compatibility (even though PCA9685 has 16 channels)
    return 8;
}

uint8_t PCA9685_Wrapper::setLedDriverModeAll(uint8_t mode)
{
    // PCA9685 doesn't have LED driver modes like PCA9634
    // This is a compatibility function that does nothing
    (void)mode;  // Suppress unused parameter warning
    return PCA963X_OK;
}

uint8_t PCA9685_Wrapper::setLedDriverMode(uint8_t channel, uint8_t mode)
{
    // PCA9685 doesn't have LED driver modes like PCA9634
    // This is a compatibility function that does nothing
    (void)channel;  // Suppress unused parameter warning
    (void)mode;
    return PCA963X_OK;
}

uint8_t PCA9685_Wrapper::write1(uint8_t channel, uint8_t value)
{
    if (!_initialized)
    {
        _error = PCA963X_ERR_I2C;
        return PCA963X_ERR_I2C;
    }

    if (channel >= 8)  // Limit to 8 channels for PCA9634 compatibility
    {
        _error = PCA963X_ERR_CHAN;
        return PCA963X_ERR_CHAN;
    }

    // Convert 8-bit value to 12-bit and write to PCA9685
    uint16_t value12bit = _convert8bitTo12bit(value);
    _pwm.setPWM(channel, 0, value12bit);

    _error = PCA963X_OK;
    return PCA963X_OK;
}

uint8_t PCA9685_Wrapper::write3(uint8_t channel, uint8_t R, uint8_t G, uint8_t B)
{
    if (!_initialized)
    {
        _error = PCA963X_ERR_I2C;
        return PCA963X_ERR_I2C;
    }

    if (channel + 2 >= 8)  // Check if all three channels fit in 0-7 range
    {
        _error = PCA963X_ERR_CHAN;
        return PCA963X_ERR_CHAN;
    }

    // Write three consecutive channels (R, G, B)
    write1(channel + 0, R);
    write1(channel + 1, G);
    write1(channel + 2, B);

    _error = PCA963X_OK;
    return PCA963X_OK;
}

uint8_t PCA9685_Wrapper::writeN(uint8_t channel, uint8_t *arr, uint8_t count)
{
    if (!_initialized)
    {
        _error = PCA963X_ERR_I2C;
        return PCA963X_ERR_I2C;
    }

    if (!arr)
    {
        _error = PCA963X_ERROR;
        return PCA963X_ERROR;
    }

    if (channel + count > 8)  // Check bounds for PCA9634 compatibility
    {
        _error = PCA963X_ERR_CHAN;
        return PCA963X_ERR_CHAN;
    }

    // Write N consecutive channels
    for (uint8_t i = 0; i < count; i++)
    {
        uint8_t result = write1(channel + i, arr[i]);
        if (result != PCA963X_OK)
        {
            return result;
        }
    }

    _error = PCA963X_OK;
    return PCA963X_OK;
}

uint8_t PCA9685_Wrapper::allOff()
{
    if (!_initialized)
    {
        _error = PCA963X_ERR_I2C;
        return PCA963X_ERR_I2C;
    }

    // Turn off all 8 channels (PCA9634 compatibility)
    for (uint8_t i = 0; i < 8; i++)
    {
        _pwm.setPWM(i, 0, 0);
    }

    _error = PCA963X_OK;
    return PCA963X_OK;
}

int PCA9685_Wrapper::lastError()
{
    int err = _error;
    _error = PCA963X_OK;  // Reset error after read
    return err;
}
