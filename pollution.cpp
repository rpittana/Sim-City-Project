#include "pollution.h"
#include "cell.h"

void spreadPollution() {
    for (int x = 0; x < grid.size(); x++) {
        for (int y = 0; y < grid[x].size(); y++) {
            if (grid[x][y]->getType() == 'I') { // if the cell is an industrial cell
                int basePol = grid[x][y]->getPopulation(); // base pollution
                for (int pol = basePol; pol > 0; pol--) {
                    for (int i = -(basePol - pol); i <= (basePol - pol); i++) { // loops through adjacent tiles
                        for (int j = -(basePol - pol); j <= (basePol - pol); j++) {
                            int newY = y + i;
                            int newX = x + j;
                            if (newX >= 0 && newX < grid[0].size() && newY >= 0 && newY < grid.size()) { // check bounds
                                if (grid[newX][newY]->getPollution() < pol) { // replace if pollution is smaller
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