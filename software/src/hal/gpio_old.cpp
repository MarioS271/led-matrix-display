// SPDX-License-Identifier: GPL-3.0-only
/**
 * HAL Abstraction to easily manage GPIOs
 * @authors MarioS271
 */

#include "hal/gpio_old.h"

#include <soc/gpio_struct.h>
#include "helpers/halt_execution.h"
#include "logger.h"
#include "error.h"

namespace HAL::GPIO {
    level_t InputPin::get_level() const {
        return static_cast<level_t>(gpio_get_level(gpio_pin));
    }

    void OutputPin::set_level(const level_t level) const {
        // Cannot fail: the pin number is validated before a handle exists
        gpio_set_level(gpio_pin, static_cast<uint32_t>(level));
    }

    level_t OutputPin::get_level() const {
        return static_cast<level_t>(gpio_get_level(gpio_pin));
    }

    fast_gpio_path_t OutputPin::get_fast_path_data() const {
        if (gpio_pin < 32) {
            return {
                .set_register = &::GPIO.out_w1ts,
                .clear_register = &::GPIO.out_w1tc,
                .pin_mask = 1UL << gpio_pin
            };
        }

        return {
            .set_register = &::GPIO.out1_w1ts.val,
            .clear_register = &::GPIO.out1_w1tc.val,
            .pin_mask = 1UL << (gpio_pin - 32)
        };
    }

    void Controller::enable_interrupts() const {
        ERROR_CHECK(gpio_install_isr_service(0));
        LOGI("Enabled GPIO per-pin interrupts");
    }

    InputPin Controller::add_input(const input_gpio_t gpio, const input_config_t& config) {
        configure(gpio.num, GPIO_MODE_INPUT, config.pull_mode, config.intr_type);
        return InputPin(gpio.num);
    }

    OutputPin Controller::add_output(const output_gpio_t gpio, const output_config_t& config) {
        // Set the level before enabling the output driver to avoid a glitch
        gpio_set_level(gpio.num, static_cast<uint32_t>(config.initial_level));

        // The input path stays enabled so that the level can be read back
        const gpio_mode_t mode = config.open_drain ? GPIO_MODE_INPUT_OUTPUT_OD : GPIO_MODE_INPUT_OUTPUT;
        configure(gpio.num, mode, config.pull_mode, GPIO_INTR_DISABLE);
        return OutputPin(gpio.num);
    }

    void Controller::configure(const gpio_num_t gpio_pin,
                               const gpio_mode_t mode,
                               const gpio_pull_mode_t pull_mode,
                               const gpio_int_type_t intr_type) {
        const std::lock_guard lock(mutex);

        const uint64_t pin_bit = 1ULL << gpio_pin;
        if (used_pins & pin_bit) {
            halt_execution("GPIO pin is configured twice");
        }

        const bool pull_up = pull_mode == GPIO_PULLUP_ONLY || pull_mode == GPIO_PULLUP_PULLDOWN;
        const bool pull_down = pull_mode == GPIO_PULLDOWN_ONLY || pull_mode == GPIO_PULLUP_PULLDOWN;

        const gpio_config_t config = {
            .pin_bit_mask = pin_bit,
            .mode = mode,
            .pull_up_en = pull_up ? GPIO_PULLUP_ENABLE : GPIO_PULLUP_DISABLE,
            .pull_down_en = pull_down ? GPIO_PULLDOWN_ENABLE : GPIO_PULLDOWN_DISABLE,
            .intr_type = intr_type
        };
        ERROR_CHECK(gpio_config(&config));

        if (GPIO_IS_VALID_OUTPUT_GPIO(gpio_pin)) {
            ERROR_CHECK(gpio_hold_dis(gpio_pin));
        }

        used_pins |= pin_bit;
        LOGD("Initialized pin %d", static_cast<int>(gpio_pin));
    }

    void Controller::shutdown() {
        const std::lock_guard lock(mutex);

        for (int pin = 0; pin < GPIO_NUM_MAX; ++pin) {
            if (used_pins & (1ULL << pin)) {
                gpio_reset_pin(static_cast<gpio_num_t>(pin));
            }
        }

        used_pins = 0;
        LOGI("Shut down the GPIO HAL");
    }
}
