#include "commercial.h"

Commercial::Commercial(int y, int x) : Cell(y, x) {
    displayChar = 'I';
}
bool Commercial::canGrow() {
    return false;
}
char Commercial::getType() {
    return displayChar;
}