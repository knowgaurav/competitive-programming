/**
 * @file solution.cpp
 * @brief Kosaraju's Algorithm for Strongly Connected Components (SCCs)
 * 
 * A Strongly Connected Component (SCC) of a directed graph is a maximal subgraph 
 * where every vertex is reachable from every other vertex within that subgraph.
 * 
 * Core Invariants & Mathematical Mechanics:
 * 1. Condensation Graph (SCC DAG):
 *    If we collapse each SCC into a single super-node, the resulting graph is 
 *    strictly a Directed Acyclic Graph (DAG). Cycles only exist within components.
 * 2. Finish Time Invariant:
 *    If there is a directed path between SCC C1 and SCC C2 (i.e. C1 -> C2 in the SCC DAG),
 *    the maximum DFS finish time among all vertices in C1 is strictly greater than 
 *    the maximum DFS finish time among all vertices in C2:
 *        max_finish_time(C1) > max_finish_time(C2)
 * 3. Transposition & Sink Isolation:
 *    In the transposed graph G^T (where all edges are reversed), C1 -> C2 becomes C1 <- C2.
 *    Starting DFS from the vertex with the latest finish time (which lies in source component C1)
 *    on G^T isolates C1 as a sink component. DFS cannot leak into C2, capturing exactly C1!
 * 
 * Time Complexity:  O(V + E) - Exactly two linear DFS passes and one linear edge reversal.
 * Space Complexity: O(V + E) - Adjacency list for G^T, O(V) visited array, and O(V) stack.
 */

#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <cassert>

using namespace std;

// ============================================================================
// PRIMARY IMPLEMENTATION: Kosaraju's Two-Pass Algorithm
// ============================================================================
class Solution {
private:
    /**
     * @brief Phase 1 Helper: DFS to record vertices in order of finish time.
     * 
     * Invariant: A vertex is pushed onto the stack ONLY AFTER all its reachable
     * descendants in the current DFS tree have finished their recursive exploration.
     * Therefore, the vertex with the global latest finish time lands at the top of the stack.
     */
    void dfsFinishOrder(int node, const vector<vector<int>>& adj, 
                        vector<bool>& visited, stack<int>& finishStack) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfsFinishOrder(neighbor, adj, visited, finishStack);
            }
        }
        // Vertex finishes only after all downstream DFS branches return
        finishStack.push(node);
    }

    /**
     * @brief Phase 3 Helper: DFS on the transposed graph (G^T) to collect SCC members.
     * 
     * Invariant: Because we process nodes in decreasing finish time on G^T,
     * the root of this DFS is a source in the original SCC DAG, which becomes a 
     * sink in the transposed SCC DAG. Hence, DFS cannot escape the current SCC!
     */
    void dfsCollectSCC(int node, const vector<vector<int>>& adjT, 
                       vector<bool>& visited, vector<int>& currentSCC) {
        visited[node] = true;
        currentSCC.push_back(node);
        for (int neighbor : adjT[node]) {
            if (!visited[neighbor]) {
                dfsCollectSCC(neighbor, adjT, visited, currentSCC);
            }
        }
    }

public:
    /**
     * @brief Finds and returns all Strongly Connected Components.
     * @param V Number of vertices (0-indexed: 0 to V - 1).
     * @param adj Adjacency list of the directed graph.
     * @return List of components, where each component is a vector of vertex IDs.
     */
    vector<vector<int>> getSCCs(int V, const vector<vector<int>>& adj) {
        stack<int> finishStack;
        vector<bool> visited(V, false);

        // --------------------------------------------------------------------
        // PHASE 1: First DFS Pass on Original Graph G
        // Compute finish times. Push each node onto stack upon finish.
        // Handles disconnected components gracefully via outer loop.
        // --------------------------------------------------------------------
        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                dfsFinishOrder(i, adj, visited, finishStack);
            }
        }

        // --------------------------------------------------------------------
        // PHASE 2: Build Transposed Graph G^T
        // Reverse every directed edge: if u -> v in G, then v -> u in G^T.
        // --------------------------------------------------------------------
        vector<vector<int>> adjT(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                adjT[v].push_back(u);
            }
        }

        // --------------------------------------------------------------------
        // PHASE 3: Second DFS Pass on Transposed Graph G^T
        // Pop vertices in descending order of original finish time.
        // Each DFS tree formed on G^T discovers exactly one distinct SCC.
        // --------------------------------------------------------------------
        fill(visited.begin(), visited.end(), false);
        vector<vector<int>> stronglyConnectedComponents;

        while (!finishStack.empty()) {
            int node = finishStack.top();
            finishStack.pop();

            // If node was already collected in an earlier component, skip it
            if (!visited[node]) {
                vector<int> currentSCC;
                dfsCollectSCC(node, adjT, visited, currentSCC);
                stronglyConnectedComponents.push_back(currentSCC);
            }
        }

        return stronglyConnectedComponents;
    }

    /**
     * @brief Counts the total number of Strongly Connected Components (GFG interface).
     * @param V Number of vertices.
     * @param adj Adjacency list.
     * @return Total count of SCCs.
     */
    int kosaraju(int V, const vector<vector<int>>& adj) {
        return getSCCs(V, adj).size();
    }
};

// ============================================================================
// COMPANION BENCHMARK IMPLEMENTATION: Tarjan's Single-Pass SCC Algorithm
// ============================================================================
namespace OptimalApproaches {

    /**
     * @brief Tarjan's Strongly Connected Components Algorithm.
     * 
     * In contrast to Kosaraju's two-pass technique, Tarjan's algorithm discovers
     * all SCCs in a SINGLE DFS pass by tracking discovery times (tin) and lowest
     * reachable ancestor times (low) using an explicit component recursion stack.
     * 
     * Trade-off:
     * - Kosaraju: Two DFS passes + graph transposition. Mentally simpler to prove.
     * - Tarjan: Single DFS pass. Uses less memory (no G^T needed), but more subtle.
     * 
     * Time Complexity:  O(V + E)
     * Space Complexity: O(V) auxiliary recursion and tracking stack (no G^T allocation).
     */
    class TarjanSCC {
    private:
        int timer = 0;

        void dfsTarjan(int u, const vector<vector<int>>& adj,
                       vector<int>& tin, vector<int>& low,
                       stack<int>& st, vector<bool>& inStack,
                       vector<vector<int>>& allSCCs) {
            tin[u] = low[u] = ++timer;
            st.push(u);
            inStack[u] = true;

            for (int v : adj[u]) {
                if (tin[v] == -1) {
                    // Tree edge: forward exploration
                    dfsTarjan(v, adj, tin, low, st, inStack, allSCCs);
                    low[u] = min(low[u], low[v]);
                } else if (inStack[v]) {
                    // Back edge / Cross edge to an active component member on the stack
                    low[u] = min(low[u], tin[v]);
                }
            }

            // If u is the root of an SCC, unwind the stack up to node u
            if (low[u] == tin[u]) {
                vector<int> component;
                while (true) {
                    int topNode = st.top();
                    st.pop();
                    inStack[topNode] = false;
                    component.push_back(topNode);
                    if (topNode == u) break;
                }
                allSCCs.push_back(component);
            }
        }

    public:
        vector<vector<int>> getSCCs(int V, const vector<vector<int>>& adj) {
            timer = 0;
            vector<int> tin(V, -1);
            vector<int> low(V, -1);
            vector<bool> inStack(V, false);
            stack<int> st;
            vector<vector<int>> allSCCs;

            for (int i = 0; i < V; ++i) {
                if (tin[i] == -1) {
                    dfsTarjan(i, adj, tin, low, st, inStack, allSCCs);
                }
            }

            return allSCCs;
        }
    };
}

// ============================================================================
// VERIFICATION DRIVER & TEST SUITE
// ============================================================================
int main() {
    Solution kosarajuSolver;
    OptimalApproaches::TarjanSCC tarjanSolver;

    // ------------------------------------------------------------------------
    // Test Case 1: Standard 5-vertex graph with two distinct SCCs
    // SCC 1: {0, 1, 2} forming cycle 0 -> 1 -> 2 -> 0
    // Edge: 2 -> 3 (connecting SCC 1 to SCC 2)
    // SCC 2: {3, 4} forming cycle 3 -> 4 -> 3
    // ------------------------------------------------------------------------
    int V1 = 5;
    vector<vector<int>> adj1(V1);
    adj1[0] = {1};
    adj1[1] = {2};
    adj1[2] = {0, 3};
    adj1[3] = {4};
    adj1[4] = {3};

    auto scc1_kosaraju = kosarajuSolver.getSCCs(V1, adj1);
    auto scc1_tarjan = tarjanSolver.getSCCs(V1, adj1);

    cout << "Test Case 1 (Cycle 0-1-2 -> Cycle 3-4):" << endl;
    cout << "  Kosaraju found " << scc1_kosaraju.size() << " SCCs." << endl;
    cout << "  Tarjan found   " << scc1_tarjan.size() << " SCCs." << endl;
    assert(scc1_kosaraju.size() == 2);
    assert(scc1_tarjan.size() == 2);

    // ------------------------------------------------------------------------
    // Test Case 2: Pure DAG (4 nodes, no cycles)
    // Every vertex must form its own trivial singleton SCC of size 1.
    // ------------------------------------------------------------------------
    int V2 = 4;
    vector<vector<int>> adj2(V2);
    adj2[0] = {1, 2};
    adj2[1] = {3};
    adj2[2] = {3};
    adj2[3] = {};

    auto scc2_kosaraju = kosarajuSolver.getSCCs(V2, adj2);
    cout << "Test Case 2 (Pure DAG):" << endl;
    cout << "  Kosaraju found " << scc2_kosaraju.size() << " SCCs (expected 4)." << endl;
    assert(scc2_kosaraju.size() == 4);

    // ------------------------------------------------------------------------
    // Test Case 3: Disconnected components (0 -> 1 -> 0) and isolated vertex 2
    // ------------------------------------------------------------------------
    int V3 = 3;
    vector<vector<int>> adj3(V3);
    adj3[0] = {1};
    adj3[1] = {0};
    adj3[2] = {};

    auto scc3_kosaraju = kosarajuSolver.getSCCs(V3, adj3);
    cout << "Test Case 3 (Disconnected nodes):" << endl;
    cout << "  Kosaraju found " << scc3_kosaraju.size() << " SCCs (expected 2)." << endl;
    assert(scc3_kosaraju.size() == 2);

    cout << "\nAll test assertions passed successfully!" << endl;
    return 0;
}
