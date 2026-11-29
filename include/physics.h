#ifndef PHYSICS_H
#define PHYSICS_H
#include "state.h"

char isDirectlyConnected(int f,int r,int nf,int nr);
bool canTraverse(char type);
void applyResourceDelta(int de,int dt);

#endif
