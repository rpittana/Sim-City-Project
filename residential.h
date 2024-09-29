#ifndef RESIDENTIAL_H
#define RESIDENTIAL_H
#include "cell.h"

class Residential : public Cell {
    public:
        Residential(int y, int x);
        char getType() override;
        bool canGrow() override;
    private:
        char displayChar;
};

#endif