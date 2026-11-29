#ifndef STATE_H
#define STATE_H
#include "config.h"

// Parallel arrays use the same item index. No user-defined classes or structs.
extern int playerFloor,playerRoom,energy,timeLeft,score,trips,auditCount;
extern bool inventory[ITEMS],objectives[OBJECTIVES];
extern int remaining[ITEMS],entityFloor[ITEMS],entityRoom[ITEMS];
extern const char symbols[ITEMS];
extern const char* names[ITEMS];
extern const char* objectiveNames[OBJECTIVES];
extern char horizontal[FLOORS][ROOMS-1];
extern bool stairs[FLOORS-1],lift1Available,lift2Available;
extern int audit[MAX_AUDIT][8];
extern char* mapText;
extern int mapLines;

#endif
