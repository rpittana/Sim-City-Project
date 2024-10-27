#include "cell.h"
#include "residential.h"
#include "utilities.h"
#include "industrial.h"
#include "commercial.h"
#include <algorithm>
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

string configFile;
string regionFile;
int timeStepMax;
int refreshRate;
string line;
vector<vector<Cell*>> grid; // main 2d grid of cells
int workers;
int goods;
int totalComPop;
int totalIndPop;
int totalResPop;
int totalPol;

void print() {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            if(grid[i][j]->getPopulation() > 0) { //show the population if its greater than 0
                cout<<grid[i][j]->getPopulation()<< " ";
            }
            else{ //else show the type
                cout<<grid[i][j]->getType()<<" ";
            }
        }
        cout << endl; //new line for each row 
    }
}

void printWithPollution(int x1, int y1, int x2, int y2) {
    for(int x = x1; x < x2; x++) {
        for(int y = y1; y < y2; y++) {
            if(grid[x][y]->getPopulation() > 0) { //show the population if its greater than 0
                if(grid[x][y]->getPollution() > 0) {
                    for(int i = 0; i < grid[x][y]->getPollution(); i++) { //add () around the cell to simulate pollution
                        cout<<"(";
                        totalPol++; //counting total pollution
                    }
                    cout<<grid[x][y]->getPopulation();
                    for(int i = 0; i < grid[x][y]->getPollution(); i++) {
                        cout<<")";
                    }
                    cout<<" ";
                    
                } else { //otherwise just show the population if pollution is 0
                    cout<<grid[x][y]->getPopulation()<< " ";
                }
                
            }
            else{ //else show the type
                if(grid[x][y]->getPollution() > 0) {
                    for(int i = 0; i < grid[x][y]->getPollution(); i++) { //add () around the cell to simulate pollution
                        cout<<"(";
                        totalPol++;
                    }
                    cout<<grid[x][y]->getType();
                    for(int i = 0; i < grid[x][y]->getPollution(); i++) {
                        cout<<")";
                    }
                    cout<<" ";
                } else { //otherwise just show the type if pollution is 0
                    cout<<grid[x][y]->getType()<<" ";
                }
            }
            switch(grid[x][y]->getType()) { //totalling up populations of each type within specified area
                case 'R':
                    totalResPop = totalResPop + grid[x][y]->getPopulation();
                    break;
                case 'I':
                    totalIndPop = totalIndPop + grid[x][y]->getPopulation();
                    break;
                case 'C':
                    totalComPop = totalComPop + grid[x][y]->getPopulation();
                    break;
            }
        }
        
        cout << endl; //new line for each row
    }
}

void spreadPollution() { //function to spread pollution
    for (int x = 0; x < grid.size(); x++) {
        for (int y = 0; y < grid[x].size(); y++) {
            if(grid[x][y]->getType() == 'I') { //if the cell is an industrial cell
                int basePol = grid[x][y]->getPopulation(); //base pollution
                for(int pol = basePol; pol > 0; pol--) {
                    for(int i = -(basePol - pol); i <= (basePol - pol); i++) { //loops through adjacent tiles
                        for(int j = -(basePol - pol); j <= (basePol - pol); j++) {
                            int newY =  y + i;
                            int newX = x + j;
                            if(newX >= 0 && newX < grid[0].size() && newY >= 0 && newY < grid.size()) { //make sure its not checking cells that are out of bounds
                                if(grid[newX][newY]->getPollution() < pol) { //if the pollution of the current cell is smaller than what it should be, replace it
                                    grid[newX][newY]->setPollution(pol);
                                }
                            }
                            
                        }
                    }
                }
            }
        }
    }
}

int main() {
    //prompt for config file
    cout<<"Name of config file (include extension ex. config.txt): ";
    cin >> configFile;
    ifstream config(configFile); //config file
    //read in config file
    while (getline(config, line)) {
            istringstream iss(line);
            string key, value;
            if (std::getline(iss, key, ':') && std::getline(iss, value)) {
            //assign values to variables based on keys
            if (key == "Region Layout") {
                regionFile = value;
            } 
            else if (key == "Time Limit") {
                timeStepMax = stoi(value);
            } 
            else if (key == "Refresh Rate") {
                refreshRate = stoi(value);
            }
        }
    }

    ifstream region(regionFile); //read in region file

    //read the region data line by line
    int tempY = 0;
    while (getline(region, line)) {
        vector<Cell*> row;
        stringstream ss(line);
        string item; //string for type

        //split the line by commas and create objects to pushback onto 2d vector
        while (getline(ss, item, ',')) {
            switch(item[0]) {
                case 'R':
                    row.push_back(new Residential(tempY, grid.size()));
                    break;
                case 'I':
                    row.push_back(new Industrial(tempY, grid.size()));
                    break;
                case 'C':
                    row.push_back(new Commercial(tempY, grid.size()));
                    break;
                case '-':
                    row.push_back(new Utilities(tempY, grid.size(), '-'));
                    break;
                case 'T':
                    row.push_back(new Utilities(tempY, grid.size(), 'T'));
                    break;
                case '#':
                    row.push_back(new Utilities(tempY, grid.size(), '#'));
                    break;
                case 'P':
                    row.push_back(new Utilities(tempY, grid.size(), 'P'));
                    break;
                case ' ':
                    row.push_back(new Cell(tempY, grid.size()));
                    break;
            }
            tempY++;
        }

        // Add the row to the 2D vector
        grid.push_back(row);
    }

    //add the neighbors
    for(int y = 0; y < grid.size(); y++) {
        for(int x = 0; x < grid[y].size(); x++) {
            for(int i = -1; i <= 1; i++) {
                for(int j = -1; j <= 1; j++) {
                    int newY =  y + i;
                    int newX = x + j;
                    if(newX >= 0 && newX < grid[0].size() && newY >= 0 && newY < grid.size()) { //make sure its not adding neighbors that are out of bounds
                            if(newX == x && newY == y) { //make sure that it's not including itself as a neighbor
                                continue;
                            }
                            else {
                                grid[y][x]->addNeighbor(grid[newY][newX]);
                            }
                        }
                    }
                }
            }
        }
    int refreshRateReset = refreshRate;
    bool wasChange = false;
    
    cout<<"Initial Region State:"<<endl;
    print();
    cout<<"Time Step Max: "<<timeStepMax<<", Refresh Rate: "<<refreshRate<<endl;
    for(int step = 0; step < timeStepMax; step++) {
        vector<Cell*> industrialList;
        vector<Cell*> commercialList;
        vector<Cell*> residentialList;
        for(int y = 0; y < grid.size(); y++) { // check each cell if it can grow with available resources
            for(int x = 0; x < grid[y].size(); x++) {
                grid[y][x]->canGrow(workers,goods);
            }
        }

        for(int y = 0; y < grid.size(); y++) { // check each cell if it is marked to grow then grow
            for(int x = 0; x < grid[y].size(); x++) {
                if(grid[y][x]->getGrowth()) {
                    if(grid[y][x]->getType() == 'R') { // rules for if the cell is Residential
                        residentialList.push_back(grid[y][x]);
                    }
                    if(grid[y][x]->getType() == 'I') { // store in list for priotization for if the cell is Industrial
                        industrialList.push_back(grid[y][x]);
                    }
                    if(grid[y][x]->getType() == 'C') { // store in list for priotization for if the cell is commercial
                        commercialList.push_back(grid[y][x]);
                    }
                    
                }
            }
        }
        //because industrial and commercial fight over a limited resources, workers and goods, we need to implement a priotization for which cell gets to grow
        Cell* winnerCell; //we are going to pick a winning Cell that gets to grow after competing for limited resources which is assumed the first one from the list after sorting
        //Commercial priortization
        for(int k = 0; k < commercialList.size(); k++) { 
            std::sort(commercialList.begin(), commercialList.end(), [](Cell* a, Cell* b) {
                return *a < *b; // dereference pointers to use the overloaded operator
            });
            winnerCell = commercialList[0];
            for(int i = 0; i < commercialList.size(); i++) {
                if(commercialList[i]->getPopulation() < winnerCell->getPopulation()) { //if the population is less than before, we know we've found our winner and exit
                    break;
                } else if(commercialList[i]->getAdjacentPopulation() > winnerCell->getAdjacentPopulation()){ //if the adjacentPopulation is bigger, its our winner
                    winnerCell = commercialList[i];
                } else if(commercialList[i]->getY() < winnerCell->getY()) { //if the cell has a smaller y
                    winnerCell = commercialList[i];
                } else if(commercialList[i]->getX() < winnerCell->getX()) { //if the cell has a smaller x
                    winnerCell = commercialList[i];
                }
            }
            if(workers >= 1 && goods >= 1) {
                winnerCell->grow();
                totalComPop++;
                workers--;
                goods--;
                winnerCell->setGrowth(false);
                //remove the winnerCell from the list
                commercialList.erase(std::remove_if(commercialList.begin(), commercialList.end(),[winnerCell](Cell* cell) { return cell == winnerCell; }),commercialList.end());
                wasChange = true;
            }
            
        }
        //Industrial priotization
        for(int k = 0; k < industrialList.size(); k++) {
            std::sort(industrialList.begin(), industrialList.end(), [](Cell* a, Cell* b) {
                return *a < *b; // dereference pointers to use the overloaded operator
            });
            winnerCell = industrialList[0];
            for(int i = 0; i < industrialList.size(); i++) {
                if(industrialList[i]->getPopulation() < winnerCell->getPopulation()) { //if the population is less than before, we know we've found our winner and exit
                    break;
                } else if(industrialList[i]->getAdjacentPopulation() > winnerCell->getAdjacentPopulation()){ //if the adjacentPopulation is bigger, its our winner
                    winnerCell = industrialList[i];
                } else if(industrialList[i]->getY() < winnerCell->getY()) { //if the cell has a smaller y
                    winnerCell = industrialList[i];
                } else if(industrialList[i]->getX() < winnerCell->getX()) { //if the cell has a smaller x
                    winnerCell = industrialList[i];
                }
            }
            if(workers >= 2) {
                winnerCell->grow();
                totalIndPop++;
                workers = workers - 2;
                goods++;
                winnerCell->setGrowth(false);
                //remove the winnerCell from the list
                industrialList.erase(std::remove_if(industrialList.begin(), industrialList.end(),[winnerCell](Cell* cell) { return cell == winnerCell; }),industrialList.end());
                wasChange = true;
            }
            
        }

        for(int i = 0; i < residentialList.size(); i++) {
            residentialList[i]->grow();
            totalResPop++;
            wasChange = true;
            workers++;
        }

        refreshRate--;
        if(refreshRate == 0) {
            cout<<endl<<"Time step "<<step + 1<<":"<<endl;
            refreshRate = refreshRateReset;
            print();
            cout<<"Workers: "<<workers<<", Goods: "<<goods<<endl;
        }
       //cout<<endl<<"Time step "<<step + 1<<":"<<endl;
       //print();
       //cout<<"Workers: "<<workers<<", Goods: "<<goods<<endl;

       if(wasChange == false) { // makes the loop stop if there was no change between time steps
        break;
       }
       wasChange = false;
    }

    cout<<endl<<"Final Region State:"<<endl;
    print();
    cout<<"Workers: "<<workers<<", Goods: "<<goods<<endl;
    cout<<"Total commercial population: "<<totalComPop<<", Total industrial population: "<<totalIndPop<<", Total residential population: "<<totalResPop<<endl;
    cout<<endl<<"Final Regional Pollution State: "<<endl;
    spreadPollution();
    printWithPollution(0,0,grid.size(),grid[0].size());
    cout<<"Total Pollution: "<<totalPol<<endl;
    cout<<endl<<"Enter in coordinates for a rectangular area within the region, x1 and y1 should be the top left corner of the rectange"<<endl;
    cout<<"x2 and y2 should be the bottom right corner. Enter each x and y coordinate one at a time."<<endl;
    int x1, x2, y1, y2;
    cout<<"x1: ";
    cin>>x1;
    cout<<"y1: ";
    cin>>y1;
    cout<<"x2: ";
    cin>>x2;
    cout<<"y2: ";
    cin>>y2;
    cout<<endl;

    totalComPop = 0;
    totalIndPop = 0;
    totalResPop = 0;
    totalPol = 0;
    if(x1 >= 0 && x1 < grid[0].size() && y1 >= 0 && y1 < grid.size()) {
        if(x2 >= 0 && x2 < grid[0].size() && y2 >= 0 && y2 < grid.size()) { //checking if it is within bounds
            printWithPollution(x1,y1,x2,y2);
        }
        else {
            cout<<"Invalid bounds"<<endl;
        }
    }
    else {
        cout<<"Invalid bounds"<<endl;
    }
    cout<<"Total specified commercial population: "<<totalComPop<<", Total specified industrial population: "<<totalIndPop<<", Total specified residential population: "<<totalResPop<<endl;
    cout<<"Total Pollution: "<<totalPol<<endl;
}


