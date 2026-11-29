#ifndef LEVEL_H
#define LEVEL_H
#include "state.h"

bool loadBuildingMap(const char* filename);
bool loadInitialState(const char* filename);
bool validateStartingRoom(int f,int r);
void releaseMap();

#endif
