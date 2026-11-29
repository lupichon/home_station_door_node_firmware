/**
 * @file    sleep.hpp
 * @brief   Deep sleep with GPIO wake-up (ESP32-C3).
 * @author  Lucas Pichon
 * @date    2026-11-29
 */

#pragma once

#include <Arduino.h>
#include "driver/gpio.h"
#include "esp_sleep.h"


// ============================================================
// Sleep class definition
// ============================================================

class Sleep
{
    // ── Public interface ────────────────────────────────────────────────────
    public:

        /**
         * @brief Arm the wake-up on a GPIO level.
         * @param pin        GPIO to watch.
         * @param wakeOnHigh true to wake when the pin goes HIGH, false for LOW.
         */
        void enableWakeOnGpio(uint8_t pin, bool wakeOnHigh);

        /** @brief Enter deep sleep. The chip restarts from setup() on wake-up. */
        [[noreturn]] void start();

        /** @brief true if the last boot was caused by a GPIO wake-up. */
        bool wokeUpFromGpio() const;

        /** @brief Release the hold on a GPIO, allowing it to change state. 
         *  @param pin GPIO to release.
         */
        void releaseHold(uint8_t pin);
};


// ============================================================
// Implementations of Sleep methods
// ============================================================

inline void Sleep::enableWakeOnGpio(uint8_t pin, bool wakeOnHigh)
{
    const gpio_num_t gpio = static_cast<gpio_num_t>(pin);

    gpio_set_direction(gpio, GPIO_MODE_INPUT);

    // Bias resistor kept during deep sleep: it holds the pin at the idle level
    // (opposite of the wake level) until the contact opens.
    if (wakeOnHigh)
    {
        gpio_pulldown_dis(gpio);
        gpio_pullup_en(gpio);
    }
    else
    {
        gpio_pullup_dis(gpio);
        gpio_pulldown_en(gpio);
    }

    // Lock the state of the GPIO during deep sleep
    gpio_hold_en(gpio);         // Lock the GPIO state
    gpio_deep_sleep_hold_en();  // Lock the GPIO state during deep sleep

    // During deep sleep, monitor the specified GPIO for the wake-up condition.
    // 1ULL << pin creates a bitmask with the bit corresponding to the pin set to 1.
    esp_deep_sleep_enable_gpio_wakeup(
        1ULL << pin,
        wakeOnHigh ? ESP_GPIO_WAKEUP_GPIO_HIGH : ESP_GPIO_WAKEUP_GPIO_LOW
    );
}

inline void Sleep::start()
{
    esp_deep_sleep_start();
}

inline bool Sleep::wokeUpFromGpio() const
{
    return esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_GPIO;
}

inline void Sleep::releaseHold(uint8_t pin)
{
    gpio_hold_dis(static_cast<gpio_num_t>(pin));    // Unlock this pin
    gpio_deep_sleep_hold_dis();                     // Disable the global hold for deep sleep
}