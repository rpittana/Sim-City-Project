#ifndef COMMERCIAL_H
#define COMMERCIAL_H
#include "cell.h"

class Commercial : public Cell {
    public:
        Commercial(int y, int x);
        char getType() override;
        bool canGrow(int availableWorkers, int availableGoods) override;
    private:
        char displayChar;
};

#endif