#include "Industrial.h"
Industrial::Industrial(int y, int x) : Cell(y, x) {
    displayChar = 'I';
}
bool Industrial::canGrow(int availableWorkers, int availableGoods) {
    if(population == 0) {
        int numContributers = 0; //number of adjacent cells that have greater than or equal population to the cell
        for(int i = 0; i<neighbors.size(); i++) {
            if(neighbors[i]->hasPower()) { //if adjacent to a powerline then grow
                if(availableWorkers >= 2) {
                    setGrowth(true);
                    return true;
                }
            }
            if(neighbors[i]->getPopulation() > population) { // if the neighbor has a population greater than 0
                numContributers++;
            }
        }
        if(numContributers >= 1) {//if adjacent to atleast 1 cell with atleast 1 population then grow
            if(availableWorkers >= 2) {
                    setGrowth(true);
                    return true;
            }
        }
        
    } 
    if(population == 1) {
        int numContributers = 0; //number of adjacent cells that have greater than or equal population to the cell
        for(int i = 0; i<neighbors.size(); i++) {
            if(neighbors[i]->getPopulation() >= population) { // if the neighbor has a population greater than or equal to 1
                numContributers++;
            }
        }
        if(numContributers >= 2) {//if adjacent to atleast 2 cell with atleast 1 population then grow
            if(availableWorkers >= 2) {
                setGrowth(true);
                return true;
            }
        }
    }
    if(population == 2) {
        int numContributers = 0; //number of adjacent cells that have greater than or equal population to the cell
        for(int i = 0; i<neighbors.size(); i++) {
            if(neighbors[i]->getPopulation() >= population) { // if the neighbor has a population greater than or equal to 2
                numContributers++;
            }
        }
        if(numContributers >= 4) {//if adjacent to atleast 4 cell with atleast 2 population then grow
            if(availableWorkers >= 2) {
                setGrowth(true);
                return true;
            }
        }
    }
    

    return false;
}
char Industrial::getType() {
    return displayChar;
}