#include "residential.h"

Residential::Residential(int y, int x) : Cell(y, x) {
    displayChar = 'R';
}
char Residential::getType() {
    return displayChar;
}
bool Residential::canGrow() {
    if(population == 0) {
        int numContributers = 0; //number of adjacent cells that have greater than or equal population to the cell
        for(int i = 0; i<neighbors.size(); i++) {
            if(neighbors[i]->hasPower()) { //if adjacent to a powerline then grow
                setGrowth(true);
                return true;
            }
            if(neighbors[i]->getPopulation() > population) { // if the neighbor has a population greater than 0
                numContributers++;
            }
        }
        if(numContributers >= 1) {//if adjacent to atleast 1 cell with atleast 1 population then grow
            setGrowth(true);
            return true;
        }
        
    }
    return false;
}
