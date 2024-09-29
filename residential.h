#ifndef RESIDENTIAL_H
#define RESIDENTIAL_H
#include "cell.h"

class Residential : public Cell {
    public:
        Residential(int x, int y);
        char getType();
        bool canGrow();
    private:
        char displayChar;
};

#endif