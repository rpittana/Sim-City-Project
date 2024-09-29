#ifndef CELL_H
#define CELL_H
#include <vector>

using namespace std;

class Cell {
    public:
        Cell(int x, int y);
        int getPopulation();
        void addNeighbor(Cell* z);
        friend bool operator< (Cell const& lhs, Cell const& rhs);
        bool canGrow();
        void grow();
        int getAdjacentPopulation();
    private:
        vector<Cell*> neighbors;
        int population;
        int xCoord;
        int yCoord;
};

#endif