// SPDX-License-Identifier: GPL-3.0-only
/**
 * HAL Abstraction to easily manage GPIOs
 * @authors MarioS271
 */

#pragma once

#include <cstdint>
#include <mutex>
#include <driver/gpio.h>
#include "log_sources.h"

/**
 * @brief A namespace containing all components of the GPIO hardware abstraction layer
 */
namespace HAL::GPIO {
    enum class level_t : uint8_t {
        LOW = 0,
        HIGH = 1
    };

    namespace detail {
        // Deliberately not constexpr: reaching one of these during constant evaluation is a compile error
        void pin_is_not_a_valid_gpio();
        void pin_is_not_output_capable();
    }

    /**
     * @brief A GPIO number which is checked at compile time to exist on the target chip
     */
    struct input_gpio_t {
        gpio_num_t num;

        consteval input_gpio_t(const gpio_num_t num) : num(num) {
            if (!GPIO_IS_VALID_GPIO(num)) detail::pin_is_not_a_valid_gpio();
        }
    };

    /**
     * @brief A GPIO number which is checked at compile time to be usable as an output
     */
    struct output_gpio_t {
        gpio_num_t num;

        consteval output_gpio_t(const gpio_num_t num) : num(num) {
            if (!GPIO_IS_VALID_OUTPUT_GPIO(num)) detail::pin_is_not_output_capable();
        }
    };

    struct input_config_t {
        gpio_pull_mode_t pull_mode = GPIO_FLOATING;
        gpio_int_type_t intr_type = GPIO_INTR_DISABLE;
    };

    struct output_config_t {
        level_t initial_level = level_t::LOW;
        bool open_drain = false;
        gpio_pull_mode_t pull_mode = GPIO_FLOATING;
    };

    struct fast_gpio_path_t {
        volatile uint32_t* set_register;
        volatile uint32_t* clear_register;
        uint32_t pin_mask;
    };

    /**
     * @brief Handle to a configured input pin, obtained from @c Controller::add_input
     * @note Invalid after @c Controller::shutdown
     */
    class InputPin {
    public:
        [[nodiscard]] level_t get_level() const;
        [[nodiscard]] gpio_num_t num() const { return gpio_pin; }

    private:
        friend class Controller;
        explicit InputPin(const gpio_num_t gpio_pin) : gpio_pin(gpio_pin) {}

        gpio_num_t gpio_pin;
    };

    /**
     * @brief Handle to a configured output pin, obtained from @c Controller::add_output
     * @note Invalid after @c Controller::shutdown
     */
    class OutputPin {
    public:
        void set_level(level_t level) const;

        /**
         * @brief Reads the level present on the pad, which may differ from the set level on open drain pins
         */
        [[nodiscard]] level_t get_level() const;

        /**
         * @brief Gets the pin bit mask and register addresses to address the pin directly, e.g. for bit-banging
         */
        [[nodiscard]] fast_gpio_path_t get_fast_path_data() const;

        [[nodiscard]] gpio_num_t num() const { return gpio_pin; }

    private:
        friend class Controller;
        explicit OutputPin(const gpio_num_t gpio_pin) : gpio_pin(gpio_pin) {}

        gpio_num_t gpio_pin;
    };

    /**
     * @brief The GPIO hardware abstraction layer's control class
     */
    class Controller {
    public:
        Controller(const Controller&) = delete;
        Controller& operator=(const Controller&) = delete;

        /**
         * @brief Gets the controller instance
         * @note The instance will be created on the first call of this function
         *
         * @return Reference to the controller object
         */
        static Controller& get_instance() {
            static Controller _instance;
            return _instance;
        }

        /**
         * @brief Installs the ETS_GPIO_INTR_SOURCE ISR service to enable per-pin interrupts
         */
        void enable_interrupts() const;

        /**
         * @brief Configures a pin as an input
         * @note Halts execution if the pin is already in use
         */
        [[nodiscard]] InputPin add_input(input_gpio_t gpio, const input_config_t& config = {});

        /**
         * @brief Configures a pin as an output
         * @note Halts execution if the pin is already in use
         */
        [[nodiscard]] OutputPin add_output(output_gpio_t gpio, const output_config_t& config = {});

        /**
         * @brief Resets all configured pins, which invalidates their handles
         */
        void shutdown();

    private:
        static constexpr const char* TAG = "HAL::GPIO";
        static constexpr log_source LOG_SOURCE = LOG_SOURCE_HAL_GPIO;

        Controller() = default;

        void configure(gpio_num_t gpio_pin, gpio_mode_t mode, gpio_pull_mode_t pull_mode, gpio_int_type_t intr_type);

        std::mutex mutex;
        uint64_t used_pins = 0;
    };
}
