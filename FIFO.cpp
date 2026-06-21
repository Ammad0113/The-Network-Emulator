#include <iostream>
#include "FIF0.h"
#include <string>
using namespace std;

//FIFO class implementation.
FIFO::FIFO() {
    front = 0;
    size = 0;
    rear = -1;
}

//Enqueue code.
void FIFO::enter(const char* item) {
    
    if (!isfull()) {
        
        rear = (rear + 1) % 25;

        int i = 0;
        
        while (item[i] != '\0' && i < 9) {
            queue[rear][i] = item[i];
            i++;
    }
        queue[rear][i] = '\0';
        size++;
    }
}

//Checking if the queue is empty.
bool FIFO::isempty()
{
    return size == 0;
}

//Checking if the queue is full.
bool FIFO::isfull() {
    return size == 25;
  
    
}

//Dequeue code.
void FIFO::remove(char* item) {
    
    if (!isempty()) {
        
        int i = 0;
        
        for (int i = 0; i < 9 && queue[front][i] != '\0'; i++)
         {
            item[i] = queue[front][i];
        }
        
        
        item[i] = '\0';
        front = (front + 1) % 25;
        size--;
    }
}
