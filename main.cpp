#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "grid.h"

ifstream file("region1.csv"); //input file
ifstream config("config.txt"); //config file
vector<vector<Grid>> grids;
int totalPop = 0;

void updateResidential(Grid& cell, const vector<vector<Grid>>& grid, int x, int y) {
    if(cell.getType() == "R") {
        int adjacentPopCount = 0;
        bool nextToPowerline = false;

        //Find adjacent cells with a higher population and for powerlines
        for(int i = -1; i <= 1; i++) {
            for(int j = -1; j <= 1; j++) {
                int newX =  x + i;
                int newY = y + j;
                if(newX >= 0 && newX < grid.size() && newY >= 0 && newY < grid[0].size()) {
                    if(grid[newX][newY].getPop() >= cell.getPop() && grid[newX][newY].getPop() != 0) { //counting adjecent cells higher or equal to pop
                        if(newX == x && newY == y) { //make sure that it's not including itself as a neighbor
                            continue;
                        }
                        else {
                            adjacentPopCount++;
                            //cout<<"Origin:("<<x<<", "<<y<<") ";
                            //cout<<"Target:("<<newX<<", "<<newY<<") ";
                        }
                    }
                    if(grid[newX][newY].getType() == "T" || grid[newX][newY].getType() == "#") {
                        nextToPowerline = true;
                    }
                }
            }
        }

        //Rules for growth
        if(cell.getPop() == 0 && nextToPowerline == true) {
            cell.setGrowth(true);
            totalPop++;
        }
        else if(cell.getPop() == 0 && adjacentPopCount >= 1) {
            cell.setGrowth(true);
            totalPop++;
        }
        else if(cell.getPop() == 1 && adjacentPopCount >= 2) {
            cell.setGrowth(true);
            totalPop++;
        }
        else if(cell.getPop() == 2 && adjacentPopCount >= 4) {
            cell.setGrowth(true);
            totalPop++;
        }
        else if(cell.getPop() == 3 && adjacentPopCount >= 6) {
            cell.setGrowth(true);
            totalPop++;
        }
        else if(cell.getPop() == 4 && adjacentPopCount >= 8) {
            cell.setGrowth(true);
            totalPop++;
        }
        nextToPowerline = false;
    }
}

void simulateStep(vector<vector<Grid>>& grid, int& availableWorkers) {
    //Calculate the population changes
    for(int x = 0; x < grid.size(); x ++) {
        for(int y = 0; y < grid[x].size(); y++) {
            if(grid[x][y].getType() == "R") { // If Residential
                updateResidential(grid[x][y], grid, x, y);
            }
        }
    } 
    for(int x = 0; x < grid.size(); x ++) {
        for(int y = 0; y < grid[x].size(); y++) {
            if(grid[x][y].getGrowth() == true) { // should population grow
                grid[x][y].setPop(grid[x][y].getPop() + 1);
                grid[x][y].setGrowth(false); 
            }
        }
    } 
}


void print() {
    for (const auto& row : grids) {
        for (const auto& item : row) {
            cout << item.getType();
            if(item.getPop() > 0) {
                cout<<"("<<item.getPop()<<")" << " ";
            }
            else{
                cout<<" ";
            }
        }
        cout << endl; // New line for each row 
    }
}
int main() {
    string line;

    int tMax = 0; //max timesteps
    int rRate = 0; //refresh rate
    int workers = 0; //available workers
    int goods = 0; //available goods

    // Read the region data line by line
    while (getline(file, line)) {
        vector<Grid> row;
        stringstream ss(line);
        Grid lot; //temp grid object
        string item; //string for type

        // Split the line by commas
        while (getline(ss, item, ',')) {
            lot.setType(item);
            row.push_back(lot);
        }

        // Add the row to the 2D vector
        grids.push_back(row);
    }
    // Read in config file
    while (getline(config, line)) {
            istringstream iss(line);
            string key, value;
            if (std::getline(iss, key, '=') && std::getline(iss, value)) {
            // Assign values to variables based on keys
            if (key == "maxTimeSteps") {
                tMax = stoi(value);
            } else if (key == "refreshRate") {
                rRate = stoi(value);
            }
        }
    }
    //for loop timestep
    int refresh = rRate;
    for(int t = 0; t < 5; t++) {
        cout<<"Stage: " << t + 1<<endl;
        simulateStep(grids, workers);
        print();
        /*if(refresh == 0) {
            print();
            refresh = rRate;
        } */
        refresh = refresh - 1;
        cout<<endl;
    }

    // Output the data to verify
    print();
    cout<<tMax<<endl;
    cout<<rRate<<endl;
    cout<<totalPop<<endl;

    return 0;
}