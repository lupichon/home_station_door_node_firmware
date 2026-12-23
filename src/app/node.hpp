/**
 * @file    node.hpp
 * @brief   Assembles every module of the door node firmware. Owns all the
 *          objects and wires them together (the only place allowed to know
 *          every module).
 * @author  Lucas Pichon
 * @date    2026-11-28
 */

#pragma once

#include <Arduino.h>

// ==================== Sensors ====================
#include "sensors/reed_switch/sensor.hpp"

// ==================== Communication ====================
#include "communication/bluetooth/bluetooth.hpp"

// ==================== board ===================
#include "board/pins.hpp"

// ==================== Platform ====================
#include "platform/sleep.hpp"

// ==================== UI ====================
#include "ui/led/led.hpp"

// ==================== Debug ====================
#include "utils/debug.hpp"

// ============================================================
// Constants
// ============================================================

namespace door_node_cst
{
    
}

// ============================================================
// Station class definition
// ============================================================

class DoorNode
{
    // ── Public interface ────────────────────────────────────────────────────
    public:
        DoorNode();

        // The station holds pointers/references to its own members
        DoorNode(const DoorNode&) = delete;
        DoorNode& operator=(const DoorNode&) = delete;

        /** @brief Initialize every module (call once from Arduino setup()). */
        void setup();

        /** @brief Run one iteration of the main loop (call from Arduino loop()). */
        void loop();

    // ── Private methods ─────────────────────────────────────────────────────
    private:
        

    // ── Private members ─────────────────────────────────────────────────────
    private:
        // ---- Sensors ----
        ReedSwitchSensor doorSensor;

        // ---- Communication ----
        BluetoothCommunication bluetooth;

        // ---- Platform ----
        Sleep sleep;

        // ---- UI ----
        LED onboardLed;
        unsigned long lastLedToggleMs = 0;
        static constexpr unsigned long LED_BLINK_INTERVAL_MS = 500;
};