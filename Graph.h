#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
using namespace std;


class Graph {
    
    int adjMatrix[25][25];
    int size;
    char names[25][10];


public:
    Graph();
    
    void setSize(int s);
    void addNode(int index, const char* name);
    void addEdge(int from, int to, int weight);
    void trim(char* str);
    int getEdge(int from, int to);
    int getSize();
    void getName(int index, char* buffer);
    int getIndex(const char* name);
};
#endif
