// Experiment 8 (Extra): Dijkstra's Shortest Path First (SPF) Algorithm for OSPF
// Note: Main Experiment 8 is Cisco Packet Tracer (router_ospf.pkt). This C++ program demonstrates OSPF's SPF algorithm.
// Windows: g++ exp08_ospf_dijkstra.cpp -o exp08.exe
#include <iostream>
#include <vector>
using namespace std;

const int INF = 99999;

int main() {
    int n, src;
    cout << "Enter number of routers: ";
    cin >> n;

    vector<vector<int>> cost(n, vector<int>(n));
    cout << "Enter cost matrix (0 for no direct link):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> cost[i][j];
            if (i != j && cost[i][j] == 0) cost[i][j] = INF;
        }
    }

    cout << "Enter source router (0 to " << n - 1 << "): ";
    cin >> src;

    vector<int> dist(n, INF), parent(n, -1);
    vector<bool> visited(n, false);
    dist[src] = 0;

    for (int count = 0; count < n - 1; count++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;

        if (u == -1 || dist[u] == INF) break;
        visited[u] = true;

        for (int v = 0; v < n; v++) {
            if (!visited[v] && dist[u] + cost[u][v] < dist[v]) {
                dist[v] = dist[u] + cost[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "\nShortest paths from Router " << src << ":\n";
    for (int i = 0; i < n; i++) {
        cout << "To Router " << i << " | Cost = " << dist[i] << " | Path: ";
        vector<int> path;
        for (int cur = i; cur != -1; cur = parent[cur]) path.push_back(cur);
        for (int k = (int)path.size() - 1; k >= 0; k--)
            cout << path[k] << (k > 0 ? " -> " : "");
        cout << "\n";
    }
    return 0;
}

/*
================================================================================
PSEUDOCODE
================================================================================
1. Read the number of routers n and the n x n link-cost matrix; treat any
   off-diagonal 0 as infinity (no direct connection).
2. Read the starting source router index.
3. Initialize every router's shortest distance to infinity, predecessor to none,
   and visited status to false, except the source router whose distance is 0.
4. Repeat up to (n - 1) times:
   - Scan all unvisited routers and pick the one with the smallest known distance.
   - If no reachable unvisited router remains, stop early.
   - Mark the chosen router as visited (its shortest path is now finalized).
   - For every unvisited neighbor, check whether going through the chosen router
     offers a lower total cost; if so, update its distance and record the chosen
     router as its predecessor.
5. For every destination router, follow predecessor links backward to the source,
   reverse the sequence, and print the total cost and full hop-by-hop path.

================================================================================
EXPLANATION
================================================================================
This program simulates the Shortest Path First (SPF / Dijkstra) algorithm used
internally by OSPF routers after they exchange Link-State Advertisements (LSAs).

1. Building the Topology Graph (`cost[][]`):
   In OSPF, every router holds a complete map of the area's link costs. Here that
   map is read into an `n x n` 2D vector `cost`. Entering `0` between two
   different routers (`i != j`) means there is no physical link between them, so
   it is replaced with `INF = 99999` to prevent invalid zero-cost shortcuts.

2. Initialization & Greedy Selection:
   Three vectors store SPF state: `dist` (best known cost from `src`), `parent`
   (previous router along that best path, initialized to `-1`), and `visited`
   (whether a router's optimal cost is finalized). Setting `dist[src] = 0` seeds
   the search. On each outer iteration, the inner scan picks the unvisited
   router `u` with minimum `dist[u]`. Because OSPF link costs are non-negative,
   no longer detour through other unvisited nodes can ever improve `dist[u]`, so
   `visited[u] = true` locks it in.

3. Edge Relaxation & Path Reconstruction:
   For every unvisited router `v`, the program checks if `dist[u] + cost[u][v] <
   dist[v]`. When a cheaper path is found via `u`, both `dist[v]` and `parent[v]
   = u` are updated. Finally, to print the route from `src` to each router `i`,
   a loop walks backward via `parent` pointers into `path` and prints it in
   reverse order (`src -> ... -> i`).
================================================================================
*/
