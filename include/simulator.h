#ifndef SIMULATOR_H
#define SIMULATOR_H
#include "state.h"

bool handleMoveCommand(int f,int r);
bool handleInspectCommand();
bool handleCollectCommand(int item);
void runSimulation();

#endif
