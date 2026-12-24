/*
 * SPDX-FileCopyrightText: 2026 M5Stack Technology CO LTD
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef M5_UNIT_ENCODER_MOTOR_SINGLE_DRIVER_HPP
#define M5_UNIT_ENCODER_MOTOR_SINGLE_DRIVER_HPP

#include "M5EncoderMotorDriverBase.hpp"

class M5UnitEncoderMotorSingleDriver : public M5EncoderMotorDriverBase {
public:
    M5UnitEncoderMotorSingleDriver();

    bool setEncoderPullup(bool enabled, uint8_t channel = 0) override;
    bool getEncoderPullup(bool& enabled, uint8_t channel = 0) override;
    bool setEncoderPullupMask(uint8_t mask) override;
    bool getEncoderPullupMask(uint8_t& mask) override;
    bool setSoftStartStop(bool enabled, uint8_t channel = 0) override;
    bool getSoftStartStop(bool& enabled, uint8_t channel = 0) override;
    bool setMotorRun(bool run) override;
    bool getMotorRun(bool& run) override;

private:
    static constexpr uint8_t REG_ENCODER_PULLUP = 0xD3;
};

#endif
