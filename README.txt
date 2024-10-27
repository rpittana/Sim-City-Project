Design developers: Aaron, Lethan, Keller, Sebastian, Ismali, and Roman

Config file:
Insert desired values for region file name, max time steps, and refresh rate AFTER the ":"
The config file should look like this:
    Region Layout:region1.csv
    Time Limit:20
    Refresh Rate:5
The name of the config file will be prompted at the beginnning of the program.
DO NOT use txt files that were created in Windows or have the \r hex code symbol at the end of each line,
otherwise the program will not correctly read in the name of the region.csv file.

How to compile:
g++ main.cpp cell.cpp commercial.cpp industrial.cpp residential.cpp utilities.cpp

How to run:
.\a.out

No bonus
No makefile