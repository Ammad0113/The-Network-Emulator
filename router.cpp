#include "router.h"
#include "Dijkstra.h"

// Router class.
Router::Router()
{
    tableSize = 0;
    selfIndex = -1;
    for (int i = 0; i < 25; i++) {
        table[i][0] = -1;
        table[i][1] = -1;
    }

}

// Build the routing table using Dijkstra's algo.
void Router::build(int graph[25][25], int size, int index)
{
    selfIndex = index;
    Dijkstra d;
    
    d.compute(graph, size, index);
    tableSize = 0;


    for (int i = 0; i < size; i++)
    {

        if (i != index)
        {
            int path[25];
            int pathLength = 0;
            d.getPath(i, path, pathLength);


            if (pathLength > 1) {
                table[tableSize][0] = i;
                table[tableSize][1] = path[1];
                tableSize++;
        }
        }
    }
}

//Builds the routing table using Dijkstras algo for shortest paths.
void Router::display(const char* selfName, char names[25][10])
{
    cout << "Routing Table for " << selfName << endl;
    
    for (int i = 0; i < tableSize; i++)
    {
        
        char dest[4], via[4];
        for (int j = 0; j < 4; j++) {
            dest[j] = names[table[i][0]][j];
            via[j] = names[table[i][1]][j];
        }

        cout << "To " << dest << " via " << via << endl;
    }
}

//Get the next hop for a given destination.
int Router::getNextHop(int destination) 
{
    for (int i = 0; i < tableSize; i++) {
        
        if (table[i][0] == destination) {
            
            return table[i][1];
        }
    }

    return -1;
}
