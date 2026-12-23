/**
 * @file    node.cpp
 * @brief   Door node construction, setup/loop entry points.
 * @author  Lucas Pichon
 * @date    2026-11-16
 */

#include "node.hpp"

using namespace door_node_cst;

// ============================================================
// Construction
// ============================================================

DoorNode::DoorNode()
        : doorSensor(REED_SWITCH_PIN),
          onboardLed(ONBOARD_LED_PIN, 0)
{
}

// ============================================================
// Entry points
// ============================================================

void DoorNode::setup()
{
    sleep.releaseHold(REED_SWITCH_PIN);
    DEBUG_BEGIN(115200);
    doorSensor.begin();
    onboardLed.begin();
    bluetooth.begin();
}

void DoorNode::loop()
{
    doorSensor.update();

    if(doorSensor.isClosed())
    {
        onboardLed.off();

        if (bluetooth.isAdvertising())
        {
            DEBUG_PRINT("The door is closed, stopping Bluetooth advertising");
            bluetooth.stopAdvertising();
        }

        DEBUG_PRINT("Going to sleep...");
        sleep.enableWakeOnGpio(REED_SWITCH_PIN, doorSensor.openLevel() == HIGH);
        sleep.start();
    }
    else
    {
        const unsigned long now = millis();
        if (now - lastLedToggleMs >= LED_BLINK_INTERVAL_MS)
        {
            onboardLed.toggle();
            lastLedToggleMs = now;
        }

        if (!bluetooth.isAdvertising())
        {
            DEBUG_PRINT("The door is open, starting Bluetooth advertising");
            bluetooth.startAdvertising();
        }
    }

    #if DEBUG_ENABLE
    static unsigned long last_time_log = 0;
    constexpr unsigned long LOG_INTERVAL_MS = 1000;
    if (millis() - last_time_log >= LOG_INTERVAL_MS)
    {
        DEBUG_PRINT("Door sensor state (" + String(millis()) + "): " + String(doorSensor.isClosed() ? "Closed" : "Open"));
        last_time_log = millis();
    }
    #endif

    delay(10);
}