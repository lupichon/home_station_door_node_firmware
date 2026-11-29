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
    : doorSensor(REED_SWITCH_PIN)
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
    bluetooth.begin();
}

void DoorNode::loop()
{
    doorSensor.update();

    if(doorSensor.isClosed())
    {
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
        if (!bluetooth.isAdvertising())
        {
            DEBUG_PRINT("The door is open, starting Bluetooth advertising");
            bluetooth.startAdvertising();
        }
    }

    delay(10);
}