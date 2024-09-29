#include "commercial.h"

Commercial::Commercial(int y, int x) : Cell(y, x) {
    displayChar = 'C';
}
bool Commercial::canGrow(int availableWorkers, int availableGoods) {
    return false;
}
char Commercial::getType() {
    return displayChar;
}