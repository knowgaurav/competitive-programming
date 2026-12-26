#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

/**
 * Problem: Three-Tier Transit Network (6 Pseudo-Nodes Dijkstra)
 *
 * Problem Statement:
 * You are given N cities numbered 1 to N. Each city belongs to one of three tiers:
 *   - Tier 1, Tier 2, or Tier 3 (given by tier[i] in {1, 2, 3}).
 *
 * There are two modes of transportation:
 * 1. Roadways: M bidirectional roads where road (u, v) has traversal cost w.
 * 2. Airways: Inter-tier flights connecting cities across tiers:
 *    - Flight between any Tier 1 city and any Tier 2 city costs a (bidirectional).
 *    - Flight between any Tier 2 city and any Tier 3 city costs b (bidirectional).
 *    - Flight between any Tier 3 city and any Tier 1 city costs c (bidirectional).
 *    - Direct intra-tier flights do not exist (travel within same tier uses roads or transfers).
 *
 * Objective:
 * For every city i in {1..N}, compute the minimum travel cost to reach ANY Tier 1 city.
 * If city i is already a Tier 1 city, the cost is 0.
 * If a city cannot reach any Tier 1 city, return -1.
 *
 * Graph Transformation (6 Pseudo-Nodes):
 * Naive flight graph has O(N^2) edges between tier pairs, causing TLE/MLE.
 * We introduce 6 auxiliary pseudo-nodes:
 *   - T1_in, T1_out
 *   - T2_in, T2_out
 *   - T3_in, T3_out
 *
 * For each city u in Tier k:
 *   - Board flight:      u -> Tk_out     (weight 0)
 *   - Disembark flight:  Tk_in -> u      (weight 0)
 *
 * Inter-tier airway edges:
 *   - T1_out -> T2_in (weight a), T2_out -> T1_in (weight a)
 *   - T2_out -> T3_in (weight b), T3_out -> T2_in (weight b)
 *   - T3_out -> T1_in (weight c), T1_out -> T3_in (weight c)
 *
 * Why split into IN and OUT?
 * Without splitting, a single pseudo-node Tk would allow u -> Tk -> v with cost 0,
 * enabling free intra-tier teleportation between distinct cities in the same tier!
 *
 * Algorithm:
 * Multi-Source Dijkstra initialized with all Tier 1 cities at distance 0.
 *
 * Time Complexity:  O((N + M) * log(N + M))
 * Space Complexity: O(N + M)
 */

struct Edge {
    int to;
    long long weight;
};

const long long INF = 1e18; // 64-bit sentinel for unreachable vertices

// Solves the minimum travel cost from every city to any Tier 1 city.
// tier array is 1-indexed (size N + 1), with values in {1, 2, 3}.
// roads is a list of {u, v, w}.
vector<long long> findMinCostToTier1(
    int n,
    const vector<int>& tier,
    const vector<vector<long long>>& roads,
    long long a,
    long long b,
    long long c
) {
    // 6 Pseudo-nodes mapped beyond the N original cities:
    // T1_in = N + 1, T1_out = N + 2
    // T2_in = N + 3, T2_out = N + 4
    // T3_in = N + 5, T3_out = N + 6
    int t1_in  = n + 1, t1_out = n + 2;
    int t2_in  = n + 3, t2_out = n + 4;
    int t3_in  = n + 5, t3_out = n + 6;

    int totalVertices = n + 6;
    vector<vector<Edge>> adj(totalVertices + 1);

    // 1. Add bidirectional roadway edges
    for (const auto& road : roads) {
        int u = (int)road[0];
        int v = (int)road[1];
        long long w = road[2];
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    // 2. Connect each city to its corresponding tier pseudo-nodes
    for (int u = 1; u <= n; ++u) {
        int t = tier[u];
        if (t == 1) {
            adj[u].push_back({t1_out, 0});
            adj[t1_in].push_back({u, 0});
        } else if (t == 2) {
            adj[u].push_back({t2_out, 0});
            adj[t2_in].push_back({u, 0});
        } else if (t == 3) {
            adj[u].push_back({t3_out, 0});
            adj[t3_in].push_back({u, 0});
        }
    }

    // 3. Connect pseudo-nodes representing inter-tier airways
    // Tier 1 <-> Tier 2 (cost a)
    adj[t1_out].push_back({t2_in, a});
    adj[t2_out].push_back({t1_in, a});

    // Tier 2 <-> Tier 3 (cost b)
    adj[t2_out].push_back({t3_in, b});
    adj[t3_out].push_back({t2_in, b});

    // Tier 3 <-> Tier 1 (cost c)
    adj[t3_out].push_back({t1_in, c});
    adj[t1_out].push_back({t3_in, c});

    // 4. Multi-Source Dijkstra starting from all Tier 1 cities
    vector<long long> dist(totalVertices + 1, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;

    for (int u = 1; u <= n; ++u) {
        if (tier[u] == 1) {
            dist[u] = 0;
            pq.push({0, u});
        }
    }

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;

        for (const auto& edge : adj[u]) {
            int v = edge.to;
            long long w = edge.weight;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    // 5. Build output for original cities 1..N
    vector<long long> result(n + 1);
    for (int u = 1; u <= n; ++u) {
        result[u] = (dist[u] == INF ? -1 : dist[u]);
    }

    return result;
}

int main() {
    // Demonstration / Verification:
    // 5 cities:
    // City 1: Tier 1
    // City 2: Tier 2
    // City 3: Tier 3
    // City 4: Tier 2
    // City 5: Tier 3 (isolated by road)
    int n = 5;
    vector<int> tier = {0, 1, 2, 3, 2, 3}; // 1-indexed

    // Roadways:
    // City 2 <-> City 3 with cost 15
    // City 3 <-> City 4 with cost 5
    vector<vector<long long>> roads = {
        {2, 3, 15},
        {3, 4, 5}
    };

    // Flight costs:
    // Tier 1 <-> Tier 2: a = 20
    // Tier 2 <-> Tier 3: b = 10
    // Tier 3 <-> Tier 1: c = 40
    long long a = 20, b = 10, c = 40;

    vector<long long> ans = findMinCostToTier1(n, tier, roads, a, b, c);

    cout << "City minimum costs to reach Tier 1:" << "\n";
    for (int u = 1; u <= n; ++u) {
        cout << "City " << u << " (Tier " << tier[u] << "): " << ans[u] << "\n";
    }

    // Expected Output:
    // City 1 (Tier 1): 0 (already Tier 1)
    // City 2 (Tier 2): 20 (flight T2 -> T1 costs 20)
    // City 3 (Tier 3): 30 (flight T3 -> T2 costs 10, then T2 -> T1 costs 20, total 30 < direct c=40)
    // City 4 (Tier 2): 20 (flight T2 -> T1 costs 20)
    // City 5 (Tier 3): 30 (flight T3 -> T2 -> T1 costs 10 + 20 = 30)

    return 0;
}
