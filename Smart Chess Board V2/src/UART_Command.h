#ifndef UARTCOMMAND_H
#define UARTCOMMAND_H

#include <Arduino.h>

extern String serialCommand;

bool readMove(String &move);

#endif