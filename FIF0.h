#ifndef FIFO_H
#define FIFO_H
#include<iostream>
#include<string>


using namespace std;
class FIFO
{
    char queue[25][10];
    int front;
    int rear;
    int size;

public:
    FIFO();
    bool isempty();
    bool isfull();
    void enter(const char* item);
    void remove(char* item);
};

#endif