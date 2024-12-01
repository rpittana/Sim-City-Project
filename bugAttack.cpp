#include "bugAttack.h"
#include <iostream>

Bug::Bug(int startX, int startY) {
    x = startX;
    y = startY;
    type = '@';
}
void Bug::move() {
    if (target == nullptr){
         return; //no target set
    }

    int dx = target->getX() - x;
    int dy = target->getY() - y;

    if (abs(dx) > abs(dy)) {
        //move left or right
        if (dx > 0) x++;
        else if (dx < 0) x--;
    } else {
        //move up or down
        if (dy > 0) y++;
        else if (dy < 0) y--;
    }
}
void Bug::attack() {
    if (target == nullptr) return; //no target set

    //decrease population of the target zone
    target->reducePop();

    //if population reaches 0, turn it into rubble
    if (target->getPopulation() == 0) {
        //target->setType('#'); // Rubble
    }
}
bool Bug::isAdjacentToCell(Cell* cell) {
    if (cell == nullptr) {
        return false;
    }
    return (abs(cell->getX() - x) <= 1 && abs(cell->getY() - y) <= 1);
}
void Bug::setTargetCell(Cell* target) {
    this->target = target;
}

void Bug::selectNewTarget(std::vector<Cell*>& industrial, std::vector<Cell*>& commercial, std::vector<Cell*>& residential) {
    //prioritize industrial, then commercial, then residential
    if (!industrial.empty()) {
        setTargetCell(industrial[0]);
    } else if (!commercial.empty()) {
        setTargetCell(commercial[0]);
    } else if (!residential.empty()) {
        setTargetCell(residential[0]);
    }
}

Cell* Bug::getTarget() {
    return target;
}
void Bug::setX(int newX) {
    x = newX;
}
void Bug::setY(int newY) {
    y = newY;
}
int Bug::getX(int x) {
    return x;
}
int Bug::getY(int y) {
    return y;
}

void simulateBugAttack(std::vector<std::vector<Cell*>>& grid) {
    Bug bug(0, 0);
    bool bugSpawned = false;
    std::vector<Cell*> industrialList;
    std::vector<Cell*> commercialList;
    std::vector<Cell*> residentialList;

    //search for a polluted tile and spawn bug next to it
    for (int y = 0; y < grid.size() && !bugSpawned; y++) {
        for (int x = 0; x < grid[y].size() && !bugSpawned; x++) {
            if(grid[y][x]->getPollution()) {
                //spawn bug next to the polluted cell
                if (y > 0) { 
                    bug = Bug(x, y - 1); 
                    bugSpawned = true; 
                }
                else if (x > 0) { 
                    bug = Bug(x - 1, y); bugSpawned = true; 
                }
            }
        }
    }

    //make lists of cells for different zone types (industrial, commercial, residential)
    for (int y = 0; y < grid.size(); y++) {
        for (int x = 0; x < grid[y].size(); x++) {
            Cell* cell = grid[y][x];
            if (cell->getType() == 'I') industrialList.push_back(cell);
            if (cell->getType() == 'C') commercialList.push_back(cell);
            if (cell->getType() == 'R') residentialList.push_back(cell);
        }
    }

    //simulate the bug's movement and attack
    while (true) {
        bug.move();

        //if the bug is adjacent to its target, it will attack
        if (bug.isAdjacentToCell(bug.getTarget())) {
            bug.attack();
        }

        //if the current target zone is destroyed, find a new target
        if (bug.getTarget()->getPopulation() == 0) {
            bug.selectNewTarget(industrialList, commercialList, residentialList);
        }

        //if no more targets remain, end the simulation
        if (industrialList.empty() && commercialList.empty() && residentialList.empty()) {
            std::cout << "All zones have been destroyed. Simulation ends." << std::endl;
            break;
        }
    }
}
