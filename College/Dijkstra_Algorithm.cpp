
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

void dijkstra(int V, const vector<vector<pair<int, int>>>& adj,
              int source, int destination)
{
    vector<int> dist(V, INT_MAX);

    priority_queue<pair<int, int>,
                   vector<pair<int, int>>,
                   greater<pair<int, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty())
    {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u])
            continue;

        if (u == destination)
            break;

        for (auto edge : adj[u])
        {
            int v = edge.first;
            int weight = edge.second;

            if (dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[destination] == INT_MAX)
        cout << "No path exists between the nodes.";

    else
        cout << "Shortest distance = "
             << dist[destination];
}

int main()
{
    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    vector<vector<pair<int, int>>> adj(V);

    cout << "Enter edges (u v weight):\n";

    for (int i = 0; i < E; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int source, destination;

    cout << "Enter source vertex: ";
    cin >> source;

    cout << "Enter destination vertex: ";
    cin >> destination;

    dijkstra(V, adj, source, destination);

    return 0;
}
/*
Code	What it does
vector<pair<int,int>> adj[V]	Creates adjacency list
vector<int> dist(V, INT_MAX)	Initializes all distances to infinity
priority_queue<...> pq	Creates a min-priority queue
dist[source] = 0	Sets source distance to zero
pq.push({0, source})	Inserts source into queue
pq.top()	Gets the minimum-distance entry
pq.pop()	Removes the top entry
for(auto edge : adj[u])	Visits all neighbours
dist[u] + weight < dist[v]	Checks for a shorter path
dist[v] = dist[u] + weight	Updates the shortest distance*/