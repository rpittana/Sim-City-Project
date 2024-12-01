#include "initialization.h"
#include "cell.h"
#include "residential.h"
#include "utilities.h"
#include "industrial.h"
#include "commercial.h"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

void readConfigFile(const string& configFile) {
    ifstream config(configFile);
    string line;

    while (getline(config, line)) {
        istringstream iss(line);
        string key, value;
        if (getline(iss, key, ':') && getline(iss, value)) {
            if (key == "Region Layout") {
                regionFile = value;
            } else if (key == "Time Limit") {
                timeStepMax = stoi(value);
            } else if (key == "Refresh Rate") {
                refreshRate = stoi(value);
            }
        }
    }
}

void readRegionFile(const string& regionFile) {
    ifstream region(regionFile);
    string line;
    int tempY = 0;  // Keep track of the row index

    while (getline(region, line)) {
        vector<Cell*> row;
        stringstream ss(line);
        string item;
        int tempX = 0;

        while (getline(ss, item, ',')) {
            switch(item[0]) {
                case 'R':
                    row.push_back(new Residential(tempY, tempX));
                    break;
                case 'I':
                    row.push_back(new Industrial(tempY, tempX));
                    break;
                case 'C':
                    row.push_back(new Commercial(tempY, tempX));
                    break;
                case '-':
                    row.push_back(new Utilities(tempY, tempX, '-'));
                    break;
                case 'T':
                    row.push_back(new Utilities(tempY, tempX, 'T'));
                    break;
                case '#':
                    row.push_back(new Utilities(tempY, tempX, '#'));
                    break;
                case 'P':
                    row.push_back(new Utilities(tempY, tempX, 'P'));
                    break;
                case ' ':
                    row.push_back(new Cell(tempY, tempX));
                    break;
            }
            tempX++;
        }

        grid.push_back(row);
        tempY++;
    }
}


void initializeGrid() {
    // Add neighbors
    for (int y = 0; y < grid.size(); y++) {
        for (int x = 0; x < grid[y].size(); x++) {
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    int newY =  y + i;
                    int newX = x + j;
                    if (newX >= 0 && newX < grid[0].size() && newY >= 0 && newY < grid.size()) {
                        if (newX == x && newY == y) continue;
                        grid[y][x]->addNeighbor(grid[newY][newX]);
                    }
                }
            }
        }
    }
}
