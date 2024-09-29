#ifndef RESIDENTIAL_H
#define RESIDENTIAL_H
#include "cell.h"

class Residential : public Cell {
    public:
        Residential(int x, int y);
        bool canGrow();
        void grow();
    private:
        char displayChar;
};

#endif