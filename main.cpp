#include "Network.h"
#include "router.h"
#include "ForwardMessage.h"
#include <iostream>
using namespace std;
//Main Function.
int main() {

    cout<<endl;
    cout<<endl;
    cout<<endl;

    cout << "---------------------------------------Welcome to The Network Emulator------------------------------------------" << endl<<endl;
    Network net;
    cout << "Loading network data from 'network.csv'" << endl;
    net.buildFromFile("network.csv");
    cout << "Network data loaded successfully" << endl;
    int size = net.getNodeCount();
    cout << "Node count: " << size << endl;
    int graph[25][25];
    char names[25][10];
    net.getGraph(graph);
    net.getNames(names);   
    
// Display the graph adjacency matrix
    cout <<endl<< "Graph Adjacency Matrix:"<<endl;
    for (int i = 0; i < size; ++i)
    {
        
        for (int j = 0; j < size; ++j) {
            cout << graph[i][j] << " ";
        }

        cout << endl;
    }

    cout << "\nNode Names:\n";

    for (int i = 0; i < size; ++i)
    {
        cout << "Node " << i << ": " << names[i] << endl;
    }

 // Build routing tables for routers   
    Router routers[25];

    for (int i = 0; i < size; ++i)
    {
        if (names[i][0] == 'R') {
        cout << "\nBuilding router table for " << names[i] << " (index " << i << ")" << endl;
            routers[i].build(graph, size, i);
        }
    }

    for (int i = 0; i < size; ++i)
    {
        if (names[i][0] == 'R') {
            cout << "\nRouting Table for " << names[i] << ":\n";
            routers[i].display(names[i], names);
        }

    }
 
    ForwardMessage forwarder;
    //Get source and destination nodes from user.
    char src[10], dest[10];
    cout << "\nEnter Source Node: ";
    cin >> src;
    cout << "Enter Destination Node: ";
    cin >> dest;
    forwarder.forwardMessage(graph, names, size, src, dest);
    return 0;
}
