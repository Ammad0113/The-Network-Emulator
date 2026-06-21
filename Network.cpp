#include "Network.h"
#include "FileParser.h"
#include "Graph.h"
#include <iostream>
using namespace std;


//Network class.
Network::Network()
{
    nodeCount = 0;
    for (int i = 0; i < 25; i++)
    {
        for (int j = 0; j < 25; j++) {
            
            graph[i][j] = -1;
        
        }
        for (int k = 0; k < 10; k++)
        {
            names[i][k] = '\0';
        }
    }
}

//Loads network from a CSV file and builds the graph with node names and edge weights.
void Network::buildFromFile(const char* filename)
{
    FileParser parser;
    // Read the CSV file
    parser.readCSV(filename);
  
    int rows = parser.getRowCount();
    int cols = parser.getColCount();
    Graph g;

    char buffer[10];

    nodeCount = rows - 1;
    for (int i = 0; i < nodeCount; i++)
    {
        parser.getData(i + 1, 0, buffer);
        int j = 0;
        
        while (buffer[j] != '\0' && j < 9)
        {
            names[i][j] = buffer[j];
            j++;
        }

        names[i][j] = '\0';
        g.addNode(i, buffer);
    
    }
    
    g.setSize(nodeCount);

    for (int i = 1; i < rows; i++)
    {
        
        for (int j = 1; j < cols; j++)
        {
            parser.getData(i, j, buffer);
            bool isNotQuestionMark = true;
            for (int k = 0; buffer[k] != '\0'; k++)
            {
                if (buffer[k] == '?') {

                    isNotQuestionMark = false;
                    break;
                }
            }

            if (isNotQuestionMark && buffer[0] != '\0') {
                
                int from = i - 1;
                int to = j - 1;

                int weight = 0;
                for (int k = 0; buffer[k] != '\0'; k++) {
                    weight = weight * 10 + (buffer[k] - '0');
                }
                g.addEdge(from, to, weight);
                
                g.addEdge(to, from, weight);
            }
        }
    }


    for (int i = 0; i < nodeCount; i++) {
        
        for (int j = 0; j < nodeCount; j++) {
            
            graph[i][j] = g.getEdge(i, j);
        }
    }
    
    cout << "Network data loaded successfully!" << endl;

    cout << "Node count: " << nodeCount << endl;

    cout << "Node names loaded: ";

    for (int i = 0; i < nodeCount; i++)
    {
        cout << names[i] << " ";
    }
    cout << endl;
}

//Get names of nodes and store them in the array.
void Network::getNames(char arr[25][10])
{
    for (int i = 0; i < nodeCount; i++) {
        
        for (int j = 0; j < 10; j++) {
            arr[i][j] = names[i][j];
        }
    }
}

// Copies the internal adjacency matrix to the graph array.
void Network::getGraph(int g[25][25])
{
    for (int i = 0; i < nodeCount; i++) {
        
        for (int j = 0; j < nodeCount; j++) {
            
            g[i][j] = graph[i][j];
        }
    }
}

// Returns the number of nodes.
int Network::getNodeCount() {
    return nodeCount;
}
