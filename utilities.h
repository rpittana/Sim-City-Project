#ifndef utilities_H
#define utilities_H
#include "cell.h"

class Utilities : public Cell {
    public:
        Utilities(int y, int x, char type);
        char getType() override;
        bool hasPower() override;
    private:
     char displayChar;
};

#endif