#include "output.h"
#include <string>
#include <vector>
#include "cell.h"

using namespace std;

// Function to print the grid
void print() {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            if (grid[i][j]->getPopulation() > 0) {
                cout << grid[i][j]->getPopulation() << " ";
            } else {
                cout << grid[i][j]->getType() << " ";
            }
        }
        cout << endl; // New line for each row
    }
}

// Function to print the grid with pollution
void printWithPollution(int x1, int y1, int x2, int y2) {
    for (int x = x1; x < x2; x++) {
        for (int y = y1; y < y2; y++) {
            if (grid[x][y]->getPopulation() > 0) {
                if (grid[x][y]->getPollution() > 0) {
                    for (int i = 0; i < grid[x][y]->getPollution(); i++) {
                        cout << "(";
                        totalPol++; // Counting total pollution
                    }
                    cout << grid[x][y]->getPopulation();
                    for (int i = 0; i < grid[x][y]->getPollution(); i++) {
                        cout << ")";
                    }
                    cout << " ";
                } else {
                    cout << grid[x][y]->getPopulation() << " ";
                }
            } else {
                if (grid[x][y]->getPollution() > 0) {
                    for (int i = 0; i < grid[x][y]->getPollution(); i++) {
                        cout << "(";
                        totalPol++;
                    }
                    cout << grid[x][y]->getType();
                    for (int i = 0; i < grid[x][y]->getPollution(); i++) {
                        cout << ")";
                    }
                    cout << " ";
                } else {
                    cout << grid[x][y]->getType() << " ";
                }
            }

            switch (grid[x][y]->getType()) {
                case 'R':
                    totalResPop += grid[x][y]->getPopulation();
                    break;
                case 'I':
                    totalIndPop += grid[x][y]->getPopulation();
                    break;
                case 'C':
                    totalComPop += grid[x][y]->getPopulation();
                    break;
            }
        }
        cout << endl; // New line for each row
    }
}
