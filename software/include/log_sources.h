// SPDX-License-Identifier: GPL-3.0-only
/**
 * Definitions of all the possible log sources; each class must specify which one it is
 * @authors MarioS271
 */

#pragma once

#include <cstdint>

enum log_source : uint16_t {
    LOG_SOURCE_NONE = 0,
    LOG_SOURCE_SINGLETON = 1 << 0,
    LOG_SOURCE_HAL_GPIO = 1 << 1,
    LOG_SOURCE_HAL_LEDC = 1 << 2,
    LOG_SOURCE_HAL_SPI = 1 << 3,
    LOG_SOURCE_CONTROLLER_MATRIX = 1 << 4,
    LOG_SOURCE_CONTROLLER_ROW_SELECTOR = 1 << 5,
    LOG_SOURCE_CONTROLLER_SINKS = 1 << 6,
    LOG_SOURCE_CONTROLLER_BUTTON = 1 << 7,
    LOG_SOURCE_CONTROLLER_BUZZER = 1 << 8,
    LOG_SOURCE_ALL = 0xffff
};
