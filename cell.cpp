#include "cell.h"
#include <iostream>
using namespace std;

Cell::Cell(int x, int y) {
    xCoord = x;
    yCoord = y;
}
int Cell::getPopulation() {
    return population;
}
void Cell::addNeighbor(Cell* z) {
    neighbors.push_back(z);
}
bool operator< (Cell const& lhs, Cell const& rhs) {
    lhs.population < rhs.population;
}
bool Cell::canGrow() {
    return false;
}
void Cell::grow() {}
int Cell::getAdjacentPopulation() {
    int totalPop = 0;
    for(int i = 0; i < neighbors.size(); i++) {
        totalPop = totalPop + neighbors[i]->getPopulation();
    }
}