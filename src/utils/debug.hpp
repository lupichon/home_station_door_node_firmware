/**
 * @file    debug.hpp
 * @brief   Debug logging macros, compiled out when DEBUG_ENABLE is 0.
 * @author  Lucas Pichon
 * @date    2026-11-29
 */

#pragma once

#include <Arduino.h>

// Can be overridden from platformio.ini with -DDEBUG_ENABLE=1
#ifndef DEBUG_ENABLE
#define DEBUG_ENABLE 1
#endif

#if DEBUG_ENABLE
    #define DEBUG_BEGIN(baud)   Serial.begin(baud)
    #define DEBUG_PRINT(msg)    Serial.println(msg)
    #define DEBUG_PRINTF(...)   Serial.printf(__VA_ARGS__)
    #define DEBUG_FLUSH()       Serial.flush()
#else
    #define DEBUG_BEGIN(baud)   ((void)0)
    #define DEBUG_PRINT(msg)    ((void)0)
    #define DEBUG_PRINTF(...)   ((void)0)
    #define DEBUG_FLUSH()       ((void)0)
#endif