#ifndef INITIALIZATION_H
#define INITIALIZATION_H

#include <string>
#include <vector>
#include "cell.h"

// Declare variables as extern
extern string regionFile;
extern int timeStepMax;
extern int refreshRate;
extern vector<vector<Cell*>> grid;

void readConfigFile(const string& configFile);
void readRegionFile(const string& regionFile);
void initializeGrid();

#endif 
