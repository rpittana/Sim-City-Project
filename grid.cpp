#include "grid.h"
#include <iostream>
using namespace std;

Grid::Grid() {
    pop = 0;
    pol = 0;
}
Grid::Grid(int p, int l) {
    pop = p;
    pol = l;
}
void Grid::setPop(int tempPop) {
    pop = tempPop;
}
int Grid::getPop() const {
    return pop;
}
void Grid::setPol(int tempPol) {
    pol = tempPol;
}
int Grid::getPol() const {
    return pol;
}