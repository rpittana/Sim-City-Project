#ifndef POLLUTION_H
#define POLLUTION_H

#include <vector>
#include "cell.h"

// Declare the grid as an external variable
extern std::vector<std::vector<Cell*>> grid;

void spreadPollution();

#endif