#ifndef LOGGER_H
#define LOGGER_H
#include "state.h"

bool saveGameStateToFile(const char* filename);
bool loadGameStateFromFile(const char* filename);
bool writeGameSummaryReport(const char* filename);

#endif
