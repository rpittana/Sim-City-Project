#include "utilities.h"

Utilities::Utilities(int y, int x, char type) : Cell(y, x) {
    displayChar = type;
}

bool Utilities::hasPower() {
    if(displayChar == 'T') {
        return true;
    }
    if(displayChar == '#') {
        return true;
    }
    return false;
}

char Utilities::getType() {
    return displayChar;
}
