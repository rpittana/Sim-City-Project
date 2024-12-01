#include "bugAttack.h"
#include "output.h"
#include "utilities.h"
#include <iostream>

std::vector<Cell*> industrial;
std::vector<Cell*> commercial;
std::vector<Cell*> residential;

Bug::Bug(int startX, int startY) {
    x = startX;
    y = startY;
    type = '@';
}
void Bug::move(std::vector<std::vector<Cell*>>& grid) {
    if (target == nullptr){
         return; //no target set
    }

    int dx = target->getX() - x;
    int dy = target->getY() - y;

    if (abs(dx) > abs(dy)) {
        //move left or right
        if (dx > 0 && x < grid[0].size() - 1) {
            x++;
            cout<<"moved right"<<endl;
        } 
        else if (dx < 0 && x > 0) {
            x--;
            cout<<"moved left"<<endl;
        }
    } else {
        //move up or down
        if (dy > 0 && y < grid.size() - 1) {
            y++;
            cout<<"moved down"<<endl;
        }
        else if (dy < 0 && y > 0) {
            y--;
            cout<<"moved up"<<endl;
        }
    }
}
void Bug::attack() {
    if (target == nullptr) return; //no target set

    //decrease population of the target zone
    target->reducePop();
    cout<<"population decreased by 1"<<endl;

    //if population reaches 0, turn it into rubble
    if (target->getPopulation() == 0) {
        int tempX = target->getX();
        int tempY = target->getY();
        grid[tempY][tempX] = new Utilities(tempY, tempX, '_');
        cout<<"Target destroyed"<<endl;
    }
}
bool Bug::isAdjacentToCell(Cell* cell) {
    if (cell == nullptr) {
        return false;
    }
    return (abs(cell->getX() - x) <= 1 && abs(cell->getY() - y) <= 1);
}
void Bug::setTargetCell(Cell* t) {
    target = t;
}

void Bug::selectNewTarget(std::vector<Cell*>& industrial, std::vector<Cell*>& commercial, std::vector<Cell*>& residential) {
    //prioritize industrial, then commercial, then residential
        for(int i = 0; i < industrial.size(); i ++) {
            if(industrial[i]->getPopulation() > 0) {
                setTargetCell(industrial[i]);
                return;
            }
        }
        for(int i = 0; i < commercial.size(); i ++) {
            if(commercial[i]->getPopulation() > 0) {
                setTargetCell(commercial[i]);
                return;
            }
        }
        for(int i = 0; i < residential.size(); i ++) {
            if(residential[i]->getPopulation() > 0) {
                setTargetCell(residential[i]);
                return;
            }
        }
        setTargetCell(nullptr);
        return;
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
int Bug::getX() {
    return x;
}
int Bug::getY() {
    return y;
}

void Bug::bugPrint() {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            if((y == i) && (x == j)) {
                cout << '@' << " ";
            }
            else if (grid[i][j]->getPopulation() > 0) {
                cout << grid[i][j]->getPopulation() << " ";
            } else {
                cout << grid[i][j]->getType() << " ";
            }
        }
        cout << endl;
    }
    system("pause");
}

void simulateBugAttack(std::vector<std::vector<Cell*>>& grid) {
    Bug bug(0, 0);
    bool bugSpawned = false;
    

    //search for a polluted tile and spawn bug next to it
    for (int y = 0; y < grid.size() && !bugSpawned; y++) {
        for (int x = 0; x < grid[y].size() && !bugSpawned; x++) {
            if (grid[y][x]->getPollution()) {
                if (y > 0) {
                    bug.setX(x);
                    bug.setY(y - 1);
                    bugSpawned = true;
                } else if (x > 0) {
                    bug.setX(x - 1);
                    bug.setY(y);
                    bugSpawned = true;
                }
            }
        }
    }


    //make lists of cells for different zone types (industrial, commercial, residential)
    for (int y = 0; y < grid.size(); y++) {
        for (int x = 0; x < grid[y].size(); x++) {
            if (grid[y][x]->getType() == 'I') {
                if(grid[y][x]->getPopulation() > 0) {
                    industrial.push_back(grid[y][x]);
                }
            }
            if (grid[y][x]->getType() == 'C') {
                if(grid[y][x]->getPopulation() > 0) {
                    commercial.push_back(grid[y][x]);
                }
            }
            if (grid[y][x]->getType() == 'R') {
                if(grid[y][x]->getPopulation() > 0) {
                    residential.push_back(grid[y][x]);
                }
            }
        }
    }
    //simulate the bug's movement and attack
    bug.bugPrint();
    while (true) {
        bug.selectNewTarget(industrial, commercial, residential);
        if (bug.getTarget() == nullptr) {
            cout << "All has been destroyed, the simulation ends..." << endl;
            break;
        }
        cout<<"Target: "<<bug.getTarget()->getX()<< " " << bug.getTarget()->getY()<<endl;
        bug.move(grid);
        bug.bugPrint();

        //if the bug is adjacent to its target, it will attack
        if (bug.isAdjacentToCell(bug.getTarget())) {
            bug.attack();
        }

        //if the current target zone is destroyed, find a new target
        if (bug.getTarget()->getPopulation() == 0) {
            bug.selectNewTarget(industrial, commercial, residential);
        }
    }
}
