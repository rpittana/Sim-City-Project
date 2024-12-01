#include "cell.h"

Cell::Cell(int y, int x) {
    xCoord = x;
    yCoord = y;
    population = 0;
    setToGrow = false;
    pollution = 0;
}
vector<Cell*> Cell::getNeighbors() {
    return neighbors;
}
int Cell::getX() {
    return xCoord;
}
int Cell::getY() {
    return yCoord;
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
bool Cell::canGrow(int availableWorkers, int availableGoods) {
    return false;
}
void Cell::setGrowth(bool r) {
    setToGrow = r;
}
bool Cell::getGrowth() {
    return setToGrow;
}
void Cell::grow() {
    population++;
    setToGrow = false;
}

int Cell::getAdjacentPopulation() { //returns the total population of all surronding 
    int totalPop = 0;
    for(int i = 0; i < neighbors.size(); i++) {
        totalPop = totalPop + neighbors[i]->getPopulation();
    }
    return totalPop;
}

int Cell::getPollution() {
    return pollution;
}

void Cell::setPollution(int pol) {
    pollution = pol;
}

void Cell::reducePop() {
    population--;
    if(population == 0) {
        //displayChar = '#';
    }
    
}