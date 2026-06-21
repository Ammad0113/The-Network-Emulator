#ifndef FILEPARSER_H
#define FILEPARSER_H

#include <iostream>
using namespace std;

class FileParser {
    char data[25][25][10];
    int rows;
    int cols;

public:
    FileParser();
    void readCSV(const char* filename);
    void getData(int row, int col, char* buffer);
    int getRowCount();
    int getColCount();
};

#endif 
