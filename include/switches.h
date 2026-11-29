#ifndef SWITCHES_H
#define SWITCHES_H
#include "state.h"

bool verifyCabinetCode(const char* code);
bool handleUnlockCabinetCommand(const char* code);
bool handleUseCommand(int item);
bool prepareTrain();

#endif
