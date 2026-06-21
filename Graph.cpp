#include "Graph.h"
#include <iostream>
using namespace std;

//Graph class.
Graph::Graph()
{
    size = 0;
    
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 25; j++) {
            
            adjMatrix[i][j] = -1;
        }
        
        for (int k = 0; k < 10; k++) {
            
            names[i][k] = '\0';
    }
    }
}

//Set size of the graph.
void Graph::setSize(int s)
{
    size = s;
}

//Add node to the graph.
void Graph::addNode(int index, const char* name) {
    int i = 0;

    while (name[i] != '\0' && i < 9) {

        names[index][i] = name[i];
        i++;
    }
    names[index][i] = '\0';
}

//Add edge to the graph.
void Graph::addEdge(int from, int to, int weight) {
    adjMatrix[from][to] = weight;

}
//Get edge weight.
int Graph::getEdge(int from, int to)
{
    return adjMatrix[from][to];
}

//Get size of the graph.
int Graph::getSize() {
    return size;
}


//Get name of the node.
void Graph::getName(int index, char* buffer) {
    
    int i = 0;
    
    while (names[index][i] != '\0') {
        buffer[i] = names[index][i];
    i++;
    }
    
    buffer[i] = '\0';
}


//Copy string function.
void Graph::trim(char* str)
{
    int start = 0;
    while (str[start] == ' ' || str[start] == '\t' || str[start] == '\n' || str[start] == '\r') {
    start++;
    }

    int end = start;
    
    while (str[end] != '\0') {
        end++;
    }
    end--;


    while (end >= start && (str[end] == ' ' || str[end] == '\t' || str[end] == '\n' || str[end] == '\r')) {
        end--;
    }

    int i = 0;
    
    for (int j = start; j <= end; j++) {
        str[i++] = str[j];
    }
    
    str[i] = '\0';
}

//Get index of the node.
int Graph::getIndex(const char* name) {
    
    char trimmedName[10];
    int i = 0;
    
    while (name[i] != '\0' && i < 9) {
        trimmedName[i] = name[i];
        i++;
    }

    trimmedName[i] = '\0';
    trim(trimmedName);


    for (int i = 0; i < size; i++) {

        char trimmedStoredName[10];
        int j = 0;
        while (names[i][j] != '\0' && j < 9) {

            trimmedStoredName[j] = names[i][j];
            j++;
        }

        trimmedStoredName[j] = '\0';
        trim(trimmedStoredName);


        int k = 0;
        while (trimmedStoredName[k] == trimmedName[k] && trimmedStoredName[k] != '\0') {
            k++;
        }

        if (trimmedStoredName[k] == '\0' && trimmedName[k] == '\0') {
            return i;
        }
    }


    for (int i = 0; i < size; ++i) {
        int j = 0;
        while (name[j] == names[i][j] && name[j] != '\0') {
            j++;

        }
        if (name[j] == '\0' && names[i][j] == '\0') {
            return i;

        }
    }

    return -1;
}
