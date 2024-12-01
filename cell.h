#ifndef CELL_H
#define CELL_H
#include <vector>

using namespace std;

class Cell {
    public:
        Cell();
        Cell(int y, int x);
        int getPopulation();
        vector<Cell*> getNeighbors();
        int getX();
        int getY();
        virtual char getType();
        void addNeighbor(Cell* z);
        friend bool operator< (Cell const& lhs, Cell const& rhs);
        virtual bool canGrow(int availableWorkers, int availableGoods);
        bool getGrowth();
        void setGrowth(bool r);
        void grow();
        virtual bool hasPower();
        int getAdjacentPopulation();
        int getPollution();
        void setPollution(int pol);
        void reducePop();
    protected:
        vector<Cell*> neighbors;
        int population;
        int xCoord;
        int yCoord;
        bool setToGrow;
        int pollution;
};

#endif