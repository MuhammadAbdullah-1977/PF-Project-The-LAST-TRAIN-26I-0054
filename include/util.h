#ifndef UTIL_H
#define UTIL_H
#include "state.h"

int clampInt(int value,int low,int high);
bool validRoom(int f,int r);
bool parseRoom(const char* text,int& f,int& r);
int findItem(const char* word);
void resetState();
int calculateScore(const bool flags[]);
void recordAction(int action,int oldE,int oldT);

#endif
