#ifndef BUGATTACK_H
#define BUGATTACK_H

#include "cell.h"
#include <vector>

class Bug {
public:
    Bug(int startX, int startY);
    void move(std::vector<std::vector<Cell*>>& grid);
    void attack();
    void bugPrint();
    bool isAdjacentToCell(Cell* cell);
    void setTargetCell(Cell* target);
    void selectNewTarget(std::vector<Cell*>& industrial, std::vector<Cell*>& commercial, std::vector<Cell*>& residential);
    Cell* getTarget();
    void print() const;
    void setX(int newX);
    void setY(int newY);
    int getX();
    int getY();


private:
    int x, y; //bug's current position
    Cell* target; //the cell the bug is attacking
    char type; //bug type ('@')
};

//function to simulate bug attacks
void simulateBugAttack(std::vector<std::vector<Cell*>>& grid);

#endif
