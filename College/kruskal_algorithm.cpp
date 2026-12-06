
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to store information about an edge
struct Edge {
    int src, dest, weight;
    // src = Starting vertex
    // dest = Ending vertex
    // weight = Cost of connecting the two vertices
};


// Function to find the root parent of a vertex
int findParent(vector<int>& parent, int node) {

    // If the node is its own parent, it means
    // we have reached the root of that set
    if (parent[node] == node)
        return node;

    // Otherwise, search for the parent of its parent
    // This continues until we find the root parent
    // Path compression directly connects the node to the root
    return parent[node] = findParent(parent, parent[node]);
}


// Function to combine two separate sets
void unionSets(vector<int>& parent, vector<int>& rank,
               int u, int v) {

    // Find the root parent of the first vertex
    int rootU = findParent(parent, u);

    // Find the root parent of the second vertex
    int rootV = findParent(parent, v);

    // If both vertices have the same root parent,
    // they are already connected
    // So, we return without combining them
    if (rootU == rootV)
        return;

    // If the first tree has smaller rank,
    // attach its root below the second tree's root
    if (rank[rootU] < rank[rootV]) {
        parent[rootU] = rootV;
    }

    // If the second tree has smaller rank,
    // attach its root below the first tree's root
    else if (rank[rootU] > rank[rootV]) {
        parent[rootV] = rootU;
    }

    // If both trees have equal rank,
    // attach the second root below the first root
    else {
        parent[rootV] = rootU;

        // Increase the rank of the new root by 1
        // because the height of the combined tree increases
        rank[rootU]++;
    }
}


// Function to implement Kruskal's Algorithm
void kruskal(int V, vector<vector<pair<int, int>>>& adj) {

    // Create a vector to store all the edges of the graph
    vector<Edge> edges;


    // Convert the adjacency list into an edge list
    for (int i = 0; i < V; i++) {

        // Visit all the neighbours of the current vertex
        for (auto x : adj[i]) {

            // x.first stores the neighbouring vertex
            int neighbour = x.first;

            // x.second stores the weight of the edge
            int weight = x.second;

            // Since the graph is undirected, every edge
            // is stored twice in the adjacency list
            // i < neighbour ensures that we store each edge only once
            if (i < neighbour) {

                // Store source, destination and weight together
                edges.push_back({i, neighbour, weight});
            }
        }
    }


    // Sort all edges in ascending order of their weights
    // The edge with the smallest weight comes first
    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b) {
             return a.weight < b.weight;
         });


    // Create a parent array to store the parent of each vertex
    vector<int> parent(V);

    // Create a rank array and initially set every rank to 0
    vector<int> rank(V, 0);


    // Initially, every vertex is its own parent
    // This means every vertex belongs to a separate set
    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }


    // Stores the sum of weights of selected MST edges
    int totalWeight = 0;

    // Counts the number of edges selected in the MST
    int edgeCount = 0;


    cout << "\nEdges in Minimum Spanning Tree:\n";


    // Visit every edge in sorted order
    for (auto e : edges) {

        // Get the starting vertex of the current edge
        int u = e.src;

        // Get the ending vertex of the current edge
        int v = e.dest;


        // Find the root parent of both vertices
        int rootU = findParent(parent, u);
        int rootV = findParent(parent, v);


        // If both root parents are different,
        // adding this edge will not form a cycle
        if (rootU != rootV) {

            // Print the selected edge and its weight
            cout << u << " - " << v
                 << " : " << e.weight << endl;

            // Add the selected edge's weight to the total
            totalWeight += e.weight;

            // Combine the two separate sets
            // because we have selected this edge
            unionSets(parent, rank, u, v);

            // Increase the number of selected edges
            edgeCount++;


            // An MST with V vertices always contains V-1 edges
            // So, stop when we have selected V-1 edges
            if (edgeCount == V - 1)
                break;
        }
    }


    // If we could not select V-1 edges,
    // the graph is disconnected and MST does not exist
    if (edgeCount != V - 1) {
        cout << "MST does not exist. Graph is disconnected.\n";
    }

    // Otherwise, display the total minimum weight
    else {
        cout << "Total weight of MST: " << totalWeight << endl;
    }
}


// Main function: execution of the program starts here
int main() {

    // V stores the number of vertices
    // E stores the number of edges
    int V, E;


    // Ask the user to enter the number of vertices
    cout << "Enter number of vertices: ";
    cin >> V;


    // Ask the user to enter the number of edges
    cout << "Enter number of edges: ";
    cin >> E;


    // Create an adjacency list for V vertices
    // Each pair stores (neighbour, weight)
    vector<vector<pair<int, int>>> adj(V);


    cout << "Enter edges (source destination weight):\n";


    // Take information about all edges from the user
    for (int i = 0; i < E; i++) {

        // u = First vertex
        // v = Second vertex
        // w = Weight of the edge
        int u, v, w;

        cin >> u >> v >> w;


        // Add the edge from u to v with weight w
        adj[u].push_back({v, w});

        // Add the reverse edge from v to u
        // because the graph is undirected
        adj[v].push_back({u, w});
    }


    // Call Kruskal's Algorithm and pass the graph
    kruskal(V, adj);


    // End the program successfully
    return 0;
}
