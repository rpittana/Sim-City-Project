#include "cell.h"

Cell::Cell(int y, int x) {
    xCoord = x;
    yCoord = y;
    population = 0;
}
int Cell::getPopulation() {
    return population;
}
char Cell::getType() {
    return ' ';
}
void Cell::addNeighbor(Cell* z) {
    neighbors.push_back(z);
}
bool operator< (Cell const& lhs, Cell const& rhs) {
    return lhs.population < rhs.population;
}
bool Cell::hasPower() {
    return false;
}
bool Cell::canGrow() {
    return false;
}
void Cell::setGrowth(bool r) {
    setToGrow = r;
}
void Cell::grow() {
    population++;
}

int Cell::getAdjacentPopulation() { //returns the total population of all surronding 
    int totalPop = 0;
    for(int i = 0; i < neighbors.size(); i++) {
        totalPop = totalPop + neighbors[i]->getPopulation();
    }
    return totalPop;
}