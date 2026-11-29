/**
 * @file    sensor.hpp
 * @brief   Reed switch contact driver.
 * @author  Lucas Pichon
 * @date    2026-11-28
 */

#pragma once

#include <Arduino.h>


// ============================================================
// ReedSwitchSensor class definition
// ============================================================

class ReedSwitchSensor
{
    // ── Private members ───────────────────────────────────────────────────
    private:
        int pin;           // GPIO pin connected to the reed switch
        int closedLevel;   // Pin level when the contact is closed (LOW with pull-up)

        bool stableClosed = false;     // Debounced state (true = closed)
        bool lastRawClosed = false;    // Last raw reading, used to detect a change
        unsigned long rawChangedAtMs = 0;

        static constexpr unsigned long DEBOUNCE_MS = 50;

        bool readRawClosed() const;

    // ── Public interface ────────────────────────────────────────────────────
    public:

        /**
         * @param pin         GPIO pin connected to the reed switch.
         * @param closedLevel Pin level when the contact is closed (LOW with pull-up).
         */
        explicit ReedSwitchSensor(int pin, int closedLevel = LOW);

        /**
         * @brief Configure the GPIO with its internal pull-up and take the
         *        first reading as the initial state.
         */
        void begin();

        /**
         * @brief Refresh the debounced state. Call it on every loop iteration.
         */
        void update();

        /** @brief Debounced state: true if the contact is closed (magnet near). */
        bool isClosed() const;

        /** @brief Pin level that represents the open state. */
        int openLevel() const;
};


// ============================================================
// Implementations of ReedSwitchSensor methods
// ============================================================

inline ReedSwitchSensor::ReedSwitchSensor(int pin, int closedLevel)
    : pin(pin),
      closedLevel(closedLevel)
{
}

inline void ReedSwitchSensor::begin()
{
    pinMode(pin, INPUT_PULLUP);
    delayMicroseconds(100);   // Let the pull-up settle before the first reading

    lastRawClosed  = readRawClosed();
    stableClosed   = lastRawClosed;
    rawChangedAtMs = millis();
}

inline bool ReedSwitchSensor::readRawClosed() const
{
    return digitalRead(pin) == closedLevel;
}

inline void ReedSwitchSensor::update()
{
    const bool raw = readRawClosed();
    const unsigned long now = millis();

    // The reading moved: restart the stability timer
    if (raw != lastRawClosed)
    {
        lastRawClosed  = raw;
        rawChangedAtMs = now;
        return;
    }

    // The reading has been the same long enough: accept it
    if (raw != stableClosed && (now - rawChangedAtMs) >= DEBOUNCE_MS)
    {
        stableClosed = raw;
    }
}

inline bool ReedSwitchSensor::isClosed() const
{
    return stableClosed;
}

inline int ReedSwitchSensor::openLevel() const
{
    return (closedLevel == LOW) ? HIGH : LOW;
}