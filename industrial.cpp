#include "Industrial.h"

Industrial::Industrial(int y, int x) : Cell(y, x) {
    displayChar = 'I';
}
bool Industrial::canGrow() {
    return false;
}
char Industrial::getType() {
    return displayChar;
}