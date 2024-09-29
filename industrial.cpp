#include "Industrial.h"

Industrial::Industrial(int y, int x) : Cell(y, x) {
    displayChar = 'I';
}
char Industrial::getType() {
    return displayChar;
}