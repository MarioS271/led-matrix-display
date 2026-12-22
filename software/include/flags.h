// SPDX-License-Identifier: GPL-3.0-only
/**
 * Flags to configure the firmware's behaviour
 * @authors MarioS271
 */

#pragma once

#include <esp_log_level.h>
#include "log_sources.h"

/**
 * @brief A namespace containing flags for configuring the firmware
 */
namespace Flags {
    ///// LOGGING OPTIONS /////
    /**
     * @brief Enable logging in color over the serial console
     * @note Default Value: @c true
     */
    constexpr bool ENABLE_COLOR_LOGGING = true;

    /**
     * @brief Enable logging of debug messages
     * @note Default Value: @c ESP_LOG_INFO
     */
    constexpr esp_log_level_t LOWEST_LOG_LEVEL = ESP_LOG_VERBOSE;

    /**
     * @brief Enable specific modules to output verbose logs
     * @note Default Value: @c LOG_SOURCE_NONE
     */
    constexpr uint32_t ENABLED_VERBOSE_LOG_SOURCES = LOG_SOURCE_ALL;



    ///// HARDWARE OPTIONS /////
    /**
     * @brief Enables the ICM-42688-P IMU (if disabled, some functions may not be available)
     * @note Default Value: @c false
     */
    constexpr bool ENABLE_IMU = true;

    /**
     * @brief Enables the buzzer (if disabled, some functions may not be available)
     * @note Default Value: @c false
     */
    constexpr bool ENABLE_BUZZER = true;
}
