#include "grid.h"
#include <iostream>
using namespace std;

Grid::Grid() {
    pop = 0;
    pol = 0;
    type = "";
    growth = false;
}
Grid::Grid(string s) {
    pop = 0;
    pol = 0;
    type = s; 
    growth = false;
}
Grid::Grid(string s, int p, int l) {
    pop = p;
    pol = l;
    type = s;
    growth = false;
}
void Grid::setGrowth(bool temp) {
    growth = temp;
}
bool Grid::getGrowth() {
    return growth;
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