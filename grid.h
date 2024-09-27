#ifndef GRID_H
#define GRID_H

#include <iostream>
#include <string>

using namespace std;

class Grid {
    public:
        Grid(); //default constructor
        Grid(string type); //type constructor
        Grid(string type, int pop, int pol); //type, population and pollution
        //getter and setters 
        void setType(string tempType);
        void setGrowth(bool temp);
        bool getGrowth();
        string getType() const;
        void setPop(int tempPop);
        int getPop() const;
        void setPol(int tempPol);
        int getPol() const;
    private:
        string type;
        int pop; //population
        int pol; //pollution
        bool growth; //whether the grid is set to grow or not
};
#endif