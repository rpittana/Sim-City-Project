#ifndef INDUSTRIAL_H
#define INDUSTRIAL_H
#include "cell.h"

class Industrial : public Cell {
    public:
        Industrial(int y, int x);
        char getType() override;
        bool canGrow();
    private:
        char displayChar;
};

#endif