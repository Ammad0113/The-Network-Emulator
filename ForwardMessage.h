#ifndef FORWARDMESSAGE_H
#define FORWARDMESSAGE_H

#include <iostream>
using namespace std;

class ForwardMessage {

public:
    void forwardMessage(int graph[25][25], char names[25][10], int size, const char* src, const char* dest);
};


#endif 
