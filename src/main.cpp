/**
 * @file    main.cpp
 * @brief   Entry point of the HomeStation door node firmware.
 * @author  Lucas Pichon
 * @date    2026-11-28
 */

#include "app/node.hpp"

DoorNode doorNode;

void setup() { doorNode.setup(); }
void loop()  { doorNode.loop();  }