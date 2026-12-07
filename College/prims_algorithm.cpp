
#include <iostream>       // Used for input and output (cin and cout)
#include <vector>         // Used to create vectors
using namespace std;      // Allows us to write cout instead of std::cout

const int INF = 1000000000;  // A very large value representing infinity

// Function to implement Prim's Algorithm
void primsAlgorithm(int V, vector<vector<int>>& graph)
{
    // Stores the minimum edge weight required to connect each vertex
    vector<int> key(V, INF);

    // Stores the parent of each vertex in the MST
    vector<int> parent(V, -1);

    // Checks whether a vertex is already included in the MST
    vector<bool> visited(V, false);

    // We start the algorithm from vertex 0
    key[0] = 0;

    // Repeat the process until all vertices are considered
    for (int count = 0; count < V; count++)
    {
        // Initially, no minimum vertex is selected
        int minKey = INF;
        int u = -1;

        // Find the unvisited vertex having the smallest key value
        for (int v = 0; v < V; v++)
        {
            if (!visited[v] && key[v] < minKey)
            {
                minKey = key[v];  // Update the minimum weight
                u = v;            // Store the selected vertex
            }
        }

        // If no vertex is found, the graph is disconnected
        if (u == -1)
            break;

        // Mark the selected vertex as included in the MST
        visited[u] = true;

        // Check all adjacent vertices of the selected vertex
        for (int v = 0; v < V; v++)
        {
            // Check if an edge exists and the vertex is not visited
            if (!visited[v] && graph[u][v] != INF &&
                graph[u][v] < key[v])
            {
                // Update the minimum edge weight
                key[v] = graph[u][v];

                // Store the parent of this vertex
                parent[v] = u;
            }
        }
    }

    // Variable to calculate the total weight of MST
    int totalWeight = 0;

    // Count how many vertices were included
    int includedCount = 0;

    for (int i = 0; i < V; i++)
    {
        if (visited[i])
            includedCount++;
    }

    // Check whether all vertices are connected
    if (includedCount != V)
    {
        cout << "MST does not exist. Graph is disconnected.";
        return;
    }

    // Display the edges of the Minimum Spanning Tree
    cout << "\nEdges in Minimum Spanning Tree:\n";

    // Print the parent and child vertices with their weights
    for (int i = 1; i < V; i++)
    {
        cout << parent[i] << " - " << i
             << " : " << graph[i][parent[i]] << endl;

        // Add the edge weight to the total weight
        totalWeight += graph[i][parent[i]];
    }

    // Display the total weight of the MST
    cout << "Total weight of MST: " << totalWeight << endl;
}

// Main function: execution of the program starts here
int main()
{
    int V, E;

    // Ask the user to enter the number of vertices
    cout << "Enter number of vertices: ";
    cin >> V;

    // Ask the user to enter the number of edges
    cout << "Enter number of edges: ";
    cin >> E;

    // Create a V x V adjacency matrix
    // Initially, all positions contain INF (no edge)
    vector<vector<int>> graph(V, vector<int>(V, INF));

    // Distance from a vertex to itself is zero
    for (int i = 0; i < V; i++)
    {
        graph[i][i] = 0;
    }

    // Ask the user to enter the edges
    cout << "Enter edges (source destination weight):\n";

    // Read all the edges
    for (int i = 0; i < E; i++)
    {
        int u, v, w;

        cin >> u >> v >> w;

        // Store the edge in both directions because the graph is undirected
        graph[u][v] = w;
        graph[v][u] = w;
    }

    // Call Prim's Algorithm
    primsAlgorithm(V, graph);

    return 0;  // End the program successfully
}
