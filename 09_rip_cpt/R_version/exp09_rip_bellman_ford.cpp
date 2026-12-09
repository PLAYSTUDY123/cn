// Experiment 9 (Extra): Bellman-Ford (Distance Vector) Algorithm for RIP
// Note: Main Experiment 9 is Cisco Packet Tracer (router_rip.pkt). This C++ program demonstrates RIP's Bellman-Ford algorithm.
// Windows: g++ exp09_rip_bellman_ford.cpp -o exp09.exe
#include <iostream>
#include <vector>
using namespace std;

const int INF = 99999;

int main() {
    int n, src;
    cout << "Enter number of routers: ";
    cin >> n;

    vector<vector<int>> cost(n, vector<int>(n));
    cout << "Enter cost/hop matrix (0 for no direct link):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> cost[i][j];
            if (i != j && cost[i][j] == 0) cost[i][j] = INF;
        }
    }

    cout << "Enter source router (0 to " << n - 1 << "): ";
    cin >> src;

    vector<int> dist(n, INF), parent(n, -1);
    dist[src] = 0;

    for (int step = 0; step < n - 1; step++) {
        for (int u = 0; u < n; u++) {
            for (int v = 0; v < n; v++) {
                if (dist[u] != INF && dist[u] + cost[u][v] < dist[v]) {
                    dist[v] = dist[u] + cost[u][v];
                    parent[v] = u;
                }
            }
        }
    }

    cout << "\nDistance-vector table from Router " << src << ":\n";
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
1. Read the number of routers n and the n x n hop/cost matrix; convert missing
   links (off-diagonal 0s) to infinity.
2. Read the source router index.
3. Initialize distance to all routers as infinity and predecessor as none, then
   set the source router's distance to 0.
4. Perform (n - 1) relaxation rounds (corresponding to paths of up to n - 1 hops):
   - In each round, examine every directed pair (u, v).
   - If u is currently reachable and traveling through u lowers the known cost
     to v, update v's distance and set u as v's predecessor.
5. For every destination router, trace predecessors back to the source and print
   the resulting distance-vector cost and route.

================================================================================
EXPLANATION
================================================================================
This program models the Bellman-Ford distance-vector algorithm that drives the
Routing Information Protocol (RIP).

1. Graph Input & State Vectors:
   Just like the OSPF simulator, `cost` holds the `n x n` hop/cost matrix with
   disconnected router pairs (`cost[i][j] == 0` for `i != j`) set to `INF`.
   Unlike Dijkstra, Bellman-Ford does not use a `visited` array—routers learn
   paths iteratively over multiple update rounds rather than locking nodes in
   greedy order. `dist` starts at `INF` everywhere except `dist[src] = 0`, and
   `parent` tracks the previous hop for path reconstruction.

2. Iterative Relaxation (`n - 1` Passes):
   The triple nested loop runs `step` from `0` to `n - 2` (`n - 1` times). On
   every pass, it checks all pairs `(u, v)`: if `dist[u] != INF` and
   `dist[u] + cost[u][v] < dist[v]`, it relaxes `dist[v]` and sets `parent[v] = u`.
   Why `n - 1` rounds? Any simple path across `n` routers has at most `n - 1`
   hops; pass `k` guarantees all shortest paths of length `<= k` are found—much
   like RIP routers propagating routes one hop farther per 30-second update cycle.

3. Printing the Distance-Vector Table:
   For each router `i`, the program follows `parent` backward to `src`, stores
   the visited router IDs in `path`, and prints them in reverse along with `dist[i]`.
================================================================================
*/
