#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <functional>
using namespace std;

typedef vector<vector<pair<int, int> > > Graph;   // adj[u] = (neighbour, minutes)

// Dijkstra with a min heap. The road blockedU blockedV is skipped.
void dijkstra(const Graph &adj, int src, int dest, int blockedU, int blockedV) {
    int n = adj.size();
    vector<int> dist(n, INT_MAX);
    vector<int> parent(n, -1);
    priority_queue<pair<int, int>, vector<pair<int, int> >,
                   greater<pair<int, int> > > pq;       // (distance, node)

    dist[src] = 0;
    pq.push(make_pair(0, src));

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;       // outdated heap entry
        if (u == dest) break;            // shortest path to destination is final

        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;
            int w = adj[u][i].second;
            if ((u == blockedU && v == blockedV) || (u == blockedV && v == blockedU))
                continue;                // road is blocked
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    if (dist[dest] == INT_MAX) {
        cout << "No route available\n";
        return;
    }

    // walk back from destination to source, then reverse
    vector<int> path;
    for (int v = dest; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());

    cout << "Shortest Travel Time: " << dist[dest] << " minutes\n";
    cout << "Route: ";
    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << path[i];
    }
    cout << "\n";
}

int main() {
    int V, E;
    cout << "Enter V and E: ";
    if (!(cin >> V >> E) || V <= 0 || E < 0) {
        cout << "Invalid input\n";
        return 1;
    }

    Graph adj(V);
    cout << "Enter each road as: u v time\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        if (!(cin >> u >> v >> w) || u < 0 || u >= V || v < 0 || v >= V || w < 0) {
            cout << "Invalid road\n";      // Dijkstra needs non negative weights
            return 1;
        }
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }

    int src, dest;
    cout << "Enter source and destination: ";
    if (!(cin >> src >> dest) || src < 0 || src >= V || dest < 0 || dest >= V) {
        cout << "Invalid source or destination\n";
        return 1;
    }

    int bu, bv;
    cout << "Enter blocked road u v (-1 -1 for none): ";
    if (!(cin >> bu >> bv)) bu = bv = -1;
    cout << "\n";

    dijkstra(adj, src, dest, bu, bv);
    return 0;
}