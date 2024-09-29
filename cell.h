#ifndef CELL_H
#define CELL_H
#include <vector>

using namespace std;

class Cell {
    public:
        Cell();
        Cell(int y, int x);
        int getPopulation();
        virtual char getType();
        void addNeighbor(Cell* z);
        friend bool operator< (Cell const& lhs, Cell const& rhs);
        bool canGrow();
        void setGrowth(bool r);
        void grow();
        virtual bool hasPower();
        int getAdjacentPopulation();
    protected:
        vector<Cell*> neighbors;
        int population;
        int xCoord;
        int yCoord;
        bool setToGrow;
};

#endif