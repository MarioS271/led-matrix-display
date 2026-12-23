// SPDX-License-Identifier: GPL-3.0-only
/**
 * Main Singleton, owns all other classes and controls the main state
 * @authors MarioS271
 */

#pragma once

#include "hal/gpio_old.h"
#include "hal/ledc.h"
#include "hal/spi.h"
#include "log_sources.h"

class Singleton {
    static constexpr auto TAG = "singleton";
    static constexpr log_source LOG_SOURCE = LOG_SOURCE_SINGLETON;

    explicit Singleton();
    ~Singleton();

public:
    HAL::GPIO::Controller& gpio;
    HAL::LEDC::Controller& ledc;
    HAL::SPI::Controller& spi;


    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

    /**
     * @brief Gets the singleton instance
     * @note The instance will be created on the first call of this function
     *
     * @return Reference to the object
     */
    static Singleton& get_instance() {
        static Singleton _instance;
        return _instance;
    }
};
