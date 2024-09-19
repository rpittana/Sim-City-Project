#ifndef GRID_H
#define GRID_H

#include <iostream>
#include <string>

using namespace std;

class Grid {
    public:
        Grid(); //default constructor
        Grid(int pop, int pol); //population and pollution

        void setPop(int tempPop);
        int getPop() const;
        void setPol(int tempPol);
        int getPol() const;
    private:
        int pop; //population
        int pol; //pollution
};
#endif