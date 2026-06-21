#include "FileParser.h"
#include <fstream>
#include <iostream>
using namespace std;

//FileParser class
FileParser::FileParser() {
    
    rows = 0;
    cols = 0;
    for (int i = 0; i < 25; i++) {
        
        for (int j = 0; j < 25; j++) {
            
            for (int k = 0; k < 10; k++) {
                
                data[i][j][k] = '\0';
         }
    }
    }
}

//Read CSV file.
void FileParser::readCSV(const char* filename) {
    ifstream file(filename);
    if (!file)
    {
        cout << "Error opening file" << endl;
        return;
    }


    char line[256];

    rows = 0;
    cols = 0;

    while (file.getline(line, 256) && rows < 25) {
        
        int col = 0;
        int charIndex = 0;
        int i = 0;


        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == ',') {
                data[rows][col][charIndex] = '\0';
                col++;
                charIndex = 0;
            } else {
                if (charIndex < 9) {
                    data[rows][col][charIndex] = line[i];
                    charIndex++;
                }
            }
        }
        


        data[rows][col][charIndex] = '\0';  
        col++;


        if (col > cols) cols = col;
        rows++;

    }

    file.close();

    cout << "File reading complete. Rows: " << rows << ", Columns: " << cols << endl;
}

//Get data from the specified row and column.
void FileParser::getData(int row, int col, char* buffer) {
    
    int i = 0;

    while (data[row][col][i] != '\0') {
        buffer[i] = data[row][col][i];
        i++;
    }

    buffer[i] = '\0';
}
//Get number of rows.
int FileParser::getRowCount() {
    return rows;

}
//Get number of columns.
int FileParser::getColCount() {
    return cols;

}
