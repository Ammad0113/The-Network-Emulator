#ifndef NETWORK_H
#define NETWORK_H
#include <iostream>
using namespace std;


class Network {

    char names[25][10];
    int nodeCount;
    int graph[25][25];

public:

    Network();
    void buildFromFile(const char* filename);
    void getNames(char arr[25][10]);
    void getGraph(int g[25][25]);
    int getNodeCount();
};

#endif
