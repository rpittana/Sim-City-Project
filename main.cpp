#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "grid.h"

ifstream file("region1.csv"); //input file
ifstream config("config.txt"); //config file
vector<vector<Grid>> grids;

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
                    if(grid[newX][newY].getPop() >= cell.getPop()) {
                        ++adjacentPopCount;
                    }
                    if(grid[newX][newY].getType() == "T" || "#") {
                        nextToPowerline = true;
                    }
                }
            }
        }

        //Rules for growth
        if(cell.getPop() == 0 && nextToPowerline == true) {
            cell.setPop(cell.getPop() + 1);
        }
        if(cell.getPop() == 0 && adjacentPopCount >= 1) {
            cell.setPop(cell.getPop() + 1);
        }
        else if(cell.getPop() == 1 && adjacentPopCount >= 2) {
            cell.setPop(cell.getPop() + 1);
        }
        else if(cell.getPop() == 2 && adjacentPopCount >= 4) {
            cell.setPop(cell.getPop() + 1);
        }
        else if(cell.getPop() == 3 && adjacentPopCount >= 6) {
            cell.setPop(cell.getPop() + 1);
        }
        else if(cell.getPop() == 4 && adjacentPopCount >= 8) {
            cell.setPop(cell.getPop() + 1);
        }
    }
}

void print() {
    for (const auto& row : grids) {
        for (const auto& item : row) {
            cout << item.getType() << " ";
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
    for(int t = 0; t < tMax; t++) {
        if(refresh == 0) {
            print();
            refresh = rRate;
        }
        refresh = refresh - 1;
        
    }

    // Output the data to verify
    print();
    cout<<tMax<<endl;
    cout<<rRate<<endl;

    return 0;
}