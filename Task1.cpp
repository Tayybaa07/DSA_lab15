#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
#include <set>
#include <functional>
using namespace std;

struct Edge { int u, v, w; };
typedef vector<vector<pair<int, int> > > Graph;   // adj[u] = (neighbour, weight)
typedef pair<int, pair<int, int> > Item;          // (weight, (vertex, parent))

// Prim: grow one tree from vertex 0, always taking the cheapest outgoing edge
vector<Edge> prim(const Graph &adj) {
    int n = adj.size();
    vector<bool> inMST(n, false);
    vector<Edge> mst;
    priority_queue<Item, vector<Item>, greater<Item> > pq;
    pq.push(make_pair(0, make_pair(0, -1)));

    while (!pq.empty()) {
        int w = pq.top().first;
        int u = pq.top().second.first;
        int p = pq.top().second.second;
        pq.pop();
        if (inMST[u]) continue;          // would form a cycle
        inMST[u] = true;
        if (p != -1) {
            Edge e = {p, u, w};
            mst.push_back(e);
        }

        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;
            int wt = adj[u][i].second;
            if (!inMST[v]) pq.push(make_pair(wt, make_pair(v, u)));
        }
    }
    return mst;
}

// Disjoint Set Union, used by Kruskal to detect cycles
struct DSU {
    vector<int> parent, rnk;
    DSU(int n) : parent(n), rnk(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);   // path compression
        return parent[x];
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
        return true;
    }
};

bool byWeight(const Edge &a, const Edge &b) {
    return a.w < b.w;
}

// Kruskal: sort all edges, keep each one that does not form a cycle
vector<Edge> kruskal(const Graph &adj) {
    int n = adj.size();
    vector<Edge> edges, mst;
    for (int u = 0; u < n; u++)
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].first;
            if (u < v) {                              // take each edge once
                Edge e = {u, v, adj[u][i].second};
                edges.push_back(e);
            }
        }

    stable_sort(edges.begin(), edges.end(), byWeight);

    DSU dsu(n);
    for (size_t i = 0; i < edges.size(); i++)
        if (dsu.unite(edges[i].u, edges[i].v)) mst.push_back(edges[i]);
    return mst;
}

long long printMST(const string &name, const vector<Edge> &mst) {
    long long total = 0;
    cout << "\n" << name << " MST edges (in order chosen):\n";
    for (size_t i = 0; i < mst.size(); i++) {
        Edge e = mst[i];
        cout << "  " << e.u << " - " << e.v << "  (weight " << e.w << ")\n";
        total += e.w;
    }
    cout << "Total cost (" << name << "): " << total << "\n";
    return total;
}

set<pair<int, pair<int, int> > > edgeSet(const vector<Edge> &mst) {
    set<pair<int, pair<int, int> > > s;
    for (size_t i = 0; i < mst.size(); i++)      // 1-2 is same as 2-1
        s.insert(make_pair(min(mst[i].u, mst[i].v),
                           make_pair(max(mst[i].u, mst[i].v), mst[i].w)));
    return s;
}

int main() {
    int n, m;
    cout << "Enter number of vertices and edges: ";
    if (!(cin >> n >> m) || n <= 0 || m < 0) {
        cout << "Invalid input\n";
        return 1;
    }

    Graph adj(n);
    cout << "Enter each edge as: u v w\n";
    for (int i = 0; i < m; i++) {
        int u, v, w;
        if (!(cin >> u >> v >> w) || u < 0 || u >= n || v < 0 || v >= n) {
            cout << "Invalid edge\n";
            return 1;
        }
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }

    vector<Edge> p = prim(adj);
    if ((int)p.size() != n - 1) {
        cout << "Graph is not connected, no MST exists\n";
        return 1;
    }
    vector<Edge> k = kruskal(adj);

    long long primCost = printMST("Prim", p);
    long long kruskalCost = printMST("Kruskal", k);

    cout << "\n--- Comparison ---\n";
    cout << "MST cost is the same: " << (primCost == kruskalCost ? "Yes" : "No") << "\n";
    cout << "Edge sets are identical: " << (edgeSet(p) == edgeSet(k) ? "Yes" : "No") << "\n";
    return 0;
}