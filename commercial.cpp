#include "commercial.h"

Commercial::Commercial(int y, int x) : Cell(y, x) {
    displayChar = 'I';
}
char Commercial::getType() {
    return displayChar;
}