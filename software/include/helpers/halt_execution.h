// SPDX-License-Identifier: GPL-3.0-only
/**
 * Central handling of unrecoverable errors
 * @authors MarioS271
 */

#pragma once

#include <cstdio>
#include <source_location>
#include <esp_system.h>

/**
 * @brief Stops the firmware because of an unrecoverable error
 * @details The reason and the caller's location are printed by the ESP-IDF panic handler, which writes directly
 *          to the console (independent of the logger's queue). Whether the chip then reboots, halts or waits for
 *          a debugger is configured with @c CONFIG_ESP_SYSTEM_PANIC
 *
 * @param reason Short description of what went wrong
 * @param loc The location to report, defaults to the caller
 */
[[noreturn]] inline void halt_execution(const char* reason = "unrecoverable error",
                                        const std::source_location loc = std::source_location::current()) {
    char details[192];
    snprintf(details, sizeof(details), "%s (%s:%lu)",
             reason, loc.file_name(), static_cast<unsigned long>(loc.line()));
    esp_system_abort(details);
}
