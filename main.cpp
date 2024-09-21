#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "grid.h"

ifstream file("region1.csv"); //input file
ifstream config("config.txt"); //config file
vector<vector<Grid>> grids;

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
    //for loop timestep, will eventually read from config file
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