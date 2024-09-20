#include "grid.h"
#include <iostream>
using namespace std;

Grid::Grid() {
    pop = 0;
    pol = 0;
    type = "";
}
Grid::Grid(string s) {
    pop = 0;
    pol = 0;
    type = s; 
}
Grid::Grid(string s, int p, int l) {
    pop = p;
    pol = l;
    type = s;
}
void Grid::setType(string tempType) {
    type = tempType;
}
string Grid::getType() const {
    return type;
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