// SPDX-License-Identifier: GPL-3.0-only
/**
 * Firmware Entrypoint
 * @authors MarioS271
 */

#include "lib/logger/logger.h"
#include "include/helpers/delay.h"
#include "include/constants.h"
#include "include/singleton.h"

extern "C" void app_main(void) {
    constexpr auto TAG = "main";

    esp_log_level_set("gpio", ESP_LOG_NONE);

    LOGI("LED-Matrix-Display");
    LOGI("v%s by %s", Constants::VERSION, Constants::AUTHORS);
    LOGI("Hello, World!");
    LOGI("===========================");

    Singleton& singleton = Singleton::get_instance();

    singleton.gpio.enable_interrupts();

    LOGI("Switching logging mode from real mode to queue mode");
    Logger::get_instance().switch_to_queue_logging(
        xQueueCreate(64, sizeof(Logger::log_item))
    );
}
