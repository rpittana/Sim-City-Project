#ifndef OUTPUT_H
#define OUTPUT_H

#include <vector>
#include <iostream>
#include "cell.h"

extern vector<vector<Cell*>> grid;
extern int totalComPop;
extern int totalIndPop;
extern int totalResPop;
extern int totalPol;

void print();
void printWithPollution(int x1, int y1, int x2, int y2);

#endif