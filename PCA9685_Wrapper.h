#pragma once
//
//    FILE: PCA9685_Wrapper.h
//  AUTHOR: Ivory Electronics Ltd
//    DATE: 2025-12-08
// PURPOSE: Wrapper class to use PCA9685 with PCA9634 interface for testing
//     URL: Temporary testing adapter
//
// This wrapper allows BatteryLED_Manager to use a PCA9685 (16-channel, 12-bit PWM)
// temporarily for testing purposes while maintaining the PCA9634 interface.
//
// Key Differences between PCA9634 and PCA9685:
// - PCA9634: 8 channels, 8-bit PWM (0-255)
// - PCA9685: 16 channels, 12-bit PWM (0-4095)
// This wrapper handles the conversion automatically.

#include "Arduino.h"
#include "Wire.h"
#include <Adafruit_PWMServoDriver.h>

// Import PCA9634 error codes and modes for compatibility
#include "PCA9634.h"

class PCA9685_Wrapper
{
public:
    /**
     * @brief Constructor - creates wrapper around Adafruit PCA9685 driver
     * @param deviceAddress I2C address of PCA9685 (default 0x40)
     * @param wire Pointer to I2C interface
     */
    explicit PCA9685_Wrapper(const uint8_t deviceAddress, TwoWire *wire = &Wire);

    /**
     * @brief Initialize PCA9685 driver
     * @param mode1_mask Ignored for PCA9685 (PCA9634 compatibility)
     * @param mode2_mask Ignored for PCA9685 (PCA9634 compatibility)
     * @return true if initialization successful
     */
    bool begin(uint8_t mode1_mask = PCA963X_MODE1_ALLCALL,
               uint8_t mode2_mask = PCA963X_MODE2_NONE);

    /**
     * @brief Check if PCA9685 is connected and responding
     * @return true if device connected
     */
    bool isConnected();

    /**
     * @brief Get I2C address
     * @return I2C address of device
     */
    uint8_t getAddress();

    /**
     * @brief Get channel count (8 for PCA9634 compatibility, even though PCA9685 has 16)
     * @return 8 (for compatibility with BatteryLED_Manager)
     */
    uint8_t channelCount();

    /**
     * @brief Set LED driver mode for all channels
     * @param mode LED mode (PCA9634 compatibility - has no effect on PCA9685)
     * @return PCA963X_OK
     */
    uint8_t setLedDriverModeAll(uint8_t mode);

    /**
     * @brief Set LED driver mode for specific channel
     * @param channel Channel number (0-7)
     * @param mode LED mode (PCA9634 compatibility - has no effect on PCA9685)
     * @return PCA963X_OK
     */
    uint8_t setLedDriverMode(uint8_t channel, uint8_t mode);

    /**
     * @brief Write single PWM value to channel
     * @param channel Channel number (0-7 for compatibility)
     * @param value PWM value (0-255, will be scaled to 0-4095 internally)
     * @return PCA963X_OK on success
     */
    uint8_t write1(uint8_t channel, uint8_t value);

    /**
     * @brief Write RGB values to three consecutive channels
     * @param channel Starting channel number
     * @param R Red value (0-255)
     * @param G Green value (0-255)
     * @param B Blue value (0-255)
     * @return PCA963X_OK on success
     */
    uint8_t write3(uint8_t channel, uint8_t R, uint8_t G, uint8_t B);

    /**
     * @brief Write N consecutive PWM values
     * @param channel Starting channel number
     * @param arr Array of PWM values (0-255 each)
     * @param count Number of values to write
     * @return PCA963X_OK on success
     */
    uint8_t writeN(uint8_t channel, uint8_t *arr, uint8_t count);

    /**
     * @brief Turn off all channels
     * @return PCA963X_OK
     */
    uint8_t allOff();

    /**
     * @brief Get last error code
     * @return Error code (PCA9634 compatible)
     */
    int lastError();

private:
    Adafruit_PWMServoDriver _pwm;  ///< Adafruit PCA9685 driver instance
    uint8_t _address;              ///< I2C address
    TwoWire *_wire;                ///< I2C interface pointer
    int _error;                    ///< Last error code
    bool _initialized;             ///< Initialization status

    /**
     * @brief Convert 8-bit PWM value to 12-bit for PCA9685
     * @param value8bit Input value (0-255)
     * @return Output value (0-4095)
     */
    inline uint16_t _convert8bitTo12bit(uint8_t value8bit)
    {
        // Scale 0-255 to 0-4095
        return (uint16_t)value8bit << 4 | (uint16_t)value8bit >> 4;
    }
};
