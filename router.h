#ifndef ROUTER_H
#define ROUTER_H
#include <iostream>
using namespace std;


class Router
{
    
    int table[25][2];
    int tableSize;
    int selfIndex;


public:

    Router();
    void build(int graph[25][25], int size, int index);
    void display(const char* selfName, char names[25][10]);
    int getNextHop(int destination);
};

#endif
