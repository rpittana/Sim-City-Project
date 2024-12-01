Design developers: Aaron, Lethan, Keller, Sebastian, Ismali, and Roman

IMPORTANT!!!!
User will be prompted to insert the name of the config file, the user MUST include the extension to the file (.txt) when inputting it into the program
Region file MUST be csv!!!!
Pollution is represented by parenthesis, the number of () surrounding a cell represents the amount of pollution in that cell.
Example: (-) A road with a pollution of 1, ((2)) A industrial cell with a population of 2 and a pollution of 1.

Config file:
Insert desired values for region file name, max time steps, and refresh rate AFTER the ":"
!!!The config file MUST look like this:
{
Region Layout:region1.csv
Time Limit:20
Refresh Rate:5
}
ONLY include the 3 lines inbetween the brackets. The config file MUST only be 3 lines long.

The name of the config file will be prompted at the beginnning of the program.
DO NOT use txt files that were created in Windows or have the \r hex code symbol at the end of each line,
otherwise the program will not correctly read in the name of the region.csv file.

How to compile:
g++ main.cpp cell.cpp commercial.cpp industrial.cpp residential.cpp utilities.cpp pollution.cpp initialization.cpp output.cpp bugAttack.cpp

How to run:
Linux/CELL: ./a.out
Windows: .\a.exe

Bonus:
    Pollution is represented as parenthesis () surrounding each cell with the ammount of pollution increasing the amount of parenthesis surrounding
    the cell. This feature allows the user to understand how much pollution a cell has AS WELL as its type or population.
    Example: (-) A road with a pollution of 1, ((2)) A industrial cell with a population of 2 and a pollution of 1.
No makefile

Project 2:
Created bugAttack.cpp and bugAttack.h, fully implemented bugAttack.h and 50% of the project