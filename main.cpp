#include "cell.h"
#include "residential.h"
#include "utilities.h"
#include "industrial.h"
#include "commercial.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

ifstream config("config.txt"); //config file
string regionFile;
int timeStepMax;
int refreshRate;
string line;
vector<vector<Cell*>> grid; // main 2d grid of cells
int workers;
int goods;

void print() {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid[i].size(); j++) {
            cout << grid[i][j]->getType();
            if(grid[i][j]->getPopulation() > 0) {
                cout<<"("<<grid[i][j]->getPopulation()<<")" << " ";
            }
            else{
                cout<<" ";
            }
        }
        cout << endl; // New line for each row 
    }
}

int main() {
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
                    if(newX >= 0 && newX < grid.size() && newY >= 0 && newY < grid[0].size()) { //make sure its not adding neighbors that are out of bounds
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
    cout<<"Initial Region State:"<<endl;
    print();
    for(int step = 0; step < timeStepMax; step++) {
        for(int y = 0; y < grid.size(); y++) { // check each cell if it can grow
            for(int x = 0; x < grid[y].size(); x++) {
                grid[y][x]->canGrow();
            }
        }
        for(int y = 0; y < grid.size(); y++) { // check each cell if it is marked to grow then grow
            for(int x = 0; x < grid[y].size(); x++) {
                if(grid[y][x]->getGrowth()) {
                    grid[y][x]->grow();
                }
            }
        }
        refreshRate--;
        /*if(refreshRate == 0) {
            refreshRate = refreshRateReset;
            print();
        }*/
       cout<<endl<<"Time step "<<step + 1<<":"<<endl;
       print();
    }

    cout<<endl<<"Final Region State:"<<endl;
    print();

}


