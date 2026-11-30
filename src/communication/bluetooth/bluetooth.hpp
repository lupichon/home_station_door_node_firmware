/**
 * @file    bluetooth.hpp
 * @brief   BLE advertiser of the door node. Broadcasts a non-connectable
 *          packet carrying the door service UUID while the door is open.
 * @author  Lucas Pichon
 * @date    2026-11-29
 */

#pragma once

#include <Arduino.h>
#include <NimBLEDevice.h>


// ============================================================
// Constants
// ============================================================

namespace bluetooth_cst
{
    constexpr const char* DOOR_SERVICE_UUID = "12345678-1234-1234-1234-123456789005"; // UUID of the door service
    constexpr uint16_t ADV_INTERVAL_MS = 200;                                         // Advertising interval in milliseconds
}


// ============================================================
// BluetoothCommunication class definition
// ============================================================

class BluetoothCommunication
{
    // ── Public interface ────────────────────────────────────────────────────
    public:
        /** @brief Initialize the BLE stack and prepare the advertising packet. */
        void begin();

        /** @brief Start broadcasting (stays on until stop() is called). */
        void startAdvertising();

        /** @brief Stop broadcasting. */
        void stopAdvertising();

        /** @brief Check if the device is currently advertising. 
         * @return true if the device is currently advertising, false otherwise.
        */
        bool isAdvertising() const;
};


// ============================================================
// Implementations of BluetoothCommunication methods
// ============================================================

inline void BluetoothCommunication::begin()
{
    NimBLEDevice::init("");

    NimBLEAdvertising* advertising = NimBLEDevice::getAdvertising();

    const uint16_t intervalUnits = bluetooth_cst::ADV_INTERVAL_MS * 8 / 5;   // Convert ms to BLE units (0.625 ms each)

    advertising->addServiceUUID(bluetooth_cst::DOOR_SERVICE_UUID);
    advertising->setConnectableMode(BLE_GAP_CONN_MODE_NON);   // Nobody can connect
    advertising->setMinInterval(intervalUnits);
    advertising->setMaxInterval(intervalUnits);
}

inline void BluetoothCommunication::startAdvertising()
{
    NimBLEDevice::getAdvertising()->start();  
}

inline void BluetoothCommunication::stopAdvertising()
{
    NimBLEDevice::getAdvertising()->stop();
}

inline bool BluetoothCommunication::isAdvertising() const
{
    return NimBLEDevice::getAdvertising()->isAdvertising();
}