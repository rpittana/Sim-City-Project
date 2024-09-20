#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "grid.h"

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
    ifstream file("region1.csv"); //input file
    string line;

    int tMax = 20; //max timesteps
    int rRate = 5; //refresh rate

    // Read the file line by line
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

    

    // Output the data to verify
    print();

    return 0;
}