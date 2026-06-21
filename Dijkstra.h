#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <iostream>
using namespace std;

class Dijkstra
{
    int dist[25];
    bool visited[25];
    int parent[25];

public:
Dijkstra();
    void compute(int graph[25][25], int size, int start);
    int getDistance(int node);
    void getPath(int node, int* path, int& pathLength);
};

#endif 
