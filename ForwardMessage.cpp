#include "ForwardMessage.h"
#include "Dijkstra.h"
#include "Graph.h"
#include "FIF0.h"
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
using namespace std;


//To copy a string with a maximum length
void copyString(const char* src, char* dest, int maxLen)
{
    int i = 0;
    
    while (i < maxLen - 1 && src[i] != '\0') {
        
        dest[i] = src[i];
         i++;
    }
    dest[i] = '\0';
}

//Forward message.
void ForwardMessage::forwardMessage(int graph[25][25], char names[25][10], int size, const char* src, const char* dest)
{
    Graph g;
    
    g.setSize(size);
    
    for (int i = 0; i < size; i++) {
        
        g.addNode(i, names[i]);
        for (int j = 0; j < size; j++) {
            if (graph[i][j] != -1) {
                g.addEdge(i, j, graph[i][j]);
        }
    }
    }


    char trimmedSrc[10], trimmedDest[10];

    copyString(src, trimmedSrc, 10);

    copyString(dest, trimmedDest, 10);

    g.trim(trimmedSrc);
    g.trim(trimmedDest);


    int path[25];

    int pathLength = 0;

    int srcIndex = g.getIndex(trimmedSrc);

    int destIndex = g.getIndex(trimmedDest);

    Dijkstra d;

    d.compute(graph, size, srcIndex);

    d.getPath(destIndex, path, pathLength);

    FIFO incoming[25], outgoing[25];

    char initialMsg[100];

    int msgIdx = 0;

    const char* msgPrefix = "Message from ";
    while (msgPrefix[msgIdx] != '\0') {

        initialMsg[msgIdx] = msgPrefix[msgIdx];
        msgIdx++;

    }
    int i = 0;

    while (trimmedSrc[i] != '\0') {

        initialMsg[msgIdx++] = trimmedSrc[i++];
    }
    
    initialMsg[msgIdx++] = ' ';
    initialMsg[msgIdx++] = 't';
    initialMsg[msgIdx++] = 'o';
    initialMsg[msgIdx++] = ' ';
    i = 0;

    while (trimmedDest[i] != '\0') {

        initialMsg[msgIdx++] = trimmedDest[i++];
    }
    
    initialMsg[msgIdx] = '\0';
    outgoing[srcIndex].enter(initialMsg);


    for (int i = 0; i < pathLength - 1; i++) {
        
        int current = path[i];
        int next = path[i + 1];
        char msg[100];
        
        if (!outgoing[current].isempty()) {
            outgoing[current].remove(msg);
            cout << "Sending from " << names[current] << " to " << names[next] << endl;
            incoming[next].enter(msg);
            outgoing[next].enter(msg);

         
            time_t start = time(0);
            while (time(0) - start < 1) {
                
            }

        } else {
            
            cout << "No message in outgoing queue of " << names[current] << endl;
            
            break;
        }
    }

    char finalMsg[100];

    if (!incoming[destIndex].isempty())
    {
        incoming[destIndex].remove(finalMsg);
        
        cout << "Message received at " << names[destIndex] << endl;
    } else {
        cout << "Message failed to reach destination." << endl;
    }

    ofstream outfile("path.txt", ios::app);
    
    if (outfile.is_open()) {
        for (int i = 0; i < pathLength; i++) 
        {
        char nodeName[10];
        g.getName(path[i], nodeName);
            outfile << nodeName;
            if (i != pathLength - 1) outfile << " -> ";
        }
        outfile << endl;
        outfile.close();

    } else {

        cout << "Failed to open path.txt for writing." << endl;
    }
}
