
#include "Dijkstra.h"


//Dijkstras algorithm
Dijkstra::Dijkstra() {
    int i = 0;
while (i < 25) {
    dist[i] = 9999;
    visited[i] = false;
    parent[i] = -1;
    i++;
}


}

//Compute the shortest path from the start node to all other nodes
void Dijkstra::compute(int graph[25][25], int size, int start)
{
    int i = 0;
    while (i < 25) {
    dist[i] = 9999;
    visited[i] = false;
    parent[i] = -1;
    i++;
}

    
     dist[start] = 0;



    for (int count = 0; count < size - 1; count++) {
        int min = 9999, u = -1;
        for (int v = 0; v < size; v++) {
            if (!visited[v] && dist[v] <= min) {
                min = dist[v];
                u = v;
        }
        }

    if (u == -1) break;

        visited[u] = true;

        int v = 0;
        while (v < size) {
            if (!visited[v] && graph[u][v] > 0 && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
            v++;
        }
        
   
}
}
//Get distance from the start node to the specified node.
int Dijkstra::getDistance(int node)
{
    return dist[node];
}

//Get path from the start node to the specified node.
void Dijkstra::getPath(int node, int* path, int& pathLength)
{
    int temp[25];
    int index = 0;

    while (node != -1)
    {
    temp[index++] = node;
    node = parent[node];
    }

    pathLength = index;
    int i = 0;
    while (i < index) {
    path[i] = temp[index - i - 1];
    i++;
}

}
