/**
 * @file    pins.hpp
 * @brief   Defines the raw ESP32-C3 GPIO pin numbers and their assignment to
 *          the door node's sensors and peripherals.
 * @author  Lucas Pichon
 * @date    2026-11-28
 */

#pragma once

#include <Arduino.h>

// ============================================================
// GPIO
// ============================================================

// Raw ESP32-C3 GPIO pin numbers. "// Used" marks pins currently assigned
// to a sensor/peripheral below; unmarked pins are available/unused.
constexpr uint8_t PIN_GPIO_0  = 0;
constexpr uint8_t PIN_GPIO_1  = 1;
constexpr uint8_t PIN_GPIO_2  = 2;
constexpr uint8_t PIN_GPIO_3  = 3;
constexpr uint8_t PIN_GPIO_4  = 4;  // Used
constexpr uint8_t PIN_GPIO_5  = 5;
constexpr uint8_t PIN_GPIO_6  = 6;
constexpr uint8_t PIN_GPIO_7  = 7;
constexpr uint8_t PIN_GPIO_8  = 8;  // Used
constexpr uint8_t PIN_GPIO_9  = 9;
constexpr uint8_t PIN_GPIO_10 = 10;
constexpr uint8_t PIN_GPIO_20 = 20;
constexpr uint8_t PIN_GPIO_21 = 21;

// ============================================================
// Door Node
// ============================================================

// Sensor and peripheral pin assignments, mapped to the raw GPIO
// numbers above. Update here (not the sensor code) if the wiring changes.
constexpr uint8_t REED_SWITCH_PIN = PIN_GPIO_4;   // Reed switch (other leg to GND, internal pull-up)
constexpr uint8_t ONBOARD_LED_PIN = PIN_GPIO_8;   // Onboard LED