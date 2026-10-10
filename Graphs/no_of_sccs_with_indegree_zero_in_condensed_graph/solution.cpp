/**
 * @file solution.cpp
 * @brief Count the Number of Strongly Connected Components (SCCs) with In-Degree 0
 *        in the Condensation Graph (Kernel DAG).
 * 
 * Problem Formulation:
 * Given a directed graph G = (V, E), we condense every Strongly Connected Component
 * into a single super-node. In the resulting condensation graph G_cond:
 * - A directed edge exists from SCC C_u to SCC C_v if and only if C_u != C_v and
 *   there exists a directed edge (u, v) in the original graph such that u in C_u and v in C_v.
 * - G_cond is guaranteed to be a Directed Acyclic Graph (DAG).
 * - The in-degree of an SCC C_v is the number of distinct SCCs C_u pointing into C_v.
 * 
 * Goal: Compute the count of SCCs in G_cond that have in-degree == 0 (source components).
 * 
 * Significance in Big Tech / System Design:
 * 1. Minimum Source Vertices to Reach the Entire Graph:
 *    In any DAG, every node is reachable from at least one in-degree 0 source node.
 *    Therefore, to broadcast a message / trigger an execution across the entire directed graph,
 *    we must pick at least one vertex from every in-degree 0 SCC.
 *    The minimum number of starting vertices required = (Number of SCCs with in-degree 0).
 * 2. Mother Vertex Verification:
 *    A mother vertex (a vertex that can reach all other vertices) exists if and only if
 *    the condensation DAG has EXACTLY ONE SCC with in-degree 0.
 * 3. Distributed Pipeline / Microservice Roots:
 *    Identifies independent root services or upstream event triggers in circular dependency graphs.
 * 
 * Invariants & Mechanics:
 * - Intra-SCC edges (u -> v where comp[u] == comp[v]) do NOT contribute to component in-degree.
 * - Multi-edges between the same pair of SCCs must not artificially inflate the count.
 *   Using a boolean flag `hasIncoming[comp_id]` guarantees O(1) checks per edge.
 * 
 * Complexity:
 * - Time:  O(V + E) for SCC decomposition + O(V + E) for edge evaluation = O(V + E).
 * - Space: O(V + E) for Kosaraju / G^T representation (or O(V) auxiliary for Tarjan).
 */

#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
#include <cassert>

using namespace std;

// ============================================================================
// PRIMARY APPROACH: Kosaraju's Algorithm + Condensation In-Degree Counting
// ============================================================================
class Solution {
private:
    /**
     * @brief Phase 1 Helper: Standard DFS to record finish order.
     * Nodes finish only after all downstream descendants are fully explored.
     */
    void dfsFinishOrder(int node, const vector<vector<int>>& adj,
                        vector<bool>& visited, stack<int>& finishStack) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfsFinishOrder(neighbor, adj, visited, finishStack);
            }
        }
        finishStack.push(node);
    }

    /**
     * @brief Phase 3 Helper: DFS on transposed graph G^T to assign component IDs.
     * Traverses exclusively within the current SCC because cross-SCC edges are reversed.
     */
    void dfsAssignComponent(int node, const vector<vector<int>>& adjT,
                            vector<int>& compId, int currentCompId) {
        compId[node] = currentCompId;
        for (int neighbor : adjT[node]) {
            if (compId[neighbor] == -1) {
                dfsAssignComponent(neighbor, adjT, compId, currentCompId);
            }
        }
    }

public:
    /**
     * @brief Counts the number of SCCs with in-degree 0 in the condensation graph.
     * @param V Number of vertices (0 to V - 1).
     * @param adj Adjacency list of the directed graph.
     * @return Count of source SCCs (in-degree == 0).
     */
    int countZeroIndegreeSCCs(int V, const vector<vector<int>>& adj) {
        if (V == 0) return 0;

        // --------------------------------------------------------------------
        // PHASE 1: First DFS Pass on Original Graph G
        // Push vertices to stack in order of finish time (topological sort of condensation DAG).
        // --------------------------------------------------------------------
        stack<int> finishStack;
        vector<bool> visited(V, false);

        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                dfsFinishOrder(i, adj, visited, finishStack);
            }
        }

        // --------------------------------------------------------------------
        // PHASE 2: Build Transposed Graph G^T
        // Reverse every edge: if u -> v in G, then v -> u in G^T.
        // --------------------------------------------------------------------
        vector<vector<int>> adjT(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                adjT[v].push_back(u);
            }
        }

        // --------------------------------------------------------------------
        // PHASE 3: Second DFS Pass on G^T in Finish Stack Order
        // Extract SCCs and assign each vertex its component index compId[u].
        // --------------------------------------------------------------------
        vector<int> compId(V, -1);
        int numSCCs = 0;

        while (!finishStack.empty()) {
            int node = finishStack.top();
            finishStack.pop();

            if (compId[node] == -1) {
                dfsAssignComponent(node, adjT, compId, numSCCs);
                numSCCs++;
            }
        }

        // --------------------------------------------------------------------
        // PHASE 4: Condensation Graph In-Degree Evaluation
        // An edge u -> v is an inter-SCC edge if compId[u] != compId[v].
        // If an edge enters component compId[v], that component has in-degree > 0.
        // --------------------------------------------------------------------
        vector<bool> hasIncoming(numSCCs, false);

        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                if (compId[u] != compId[v]) {
                    hasIncoming[compId[v]] = true;
                }
            }
        }

        // --------------------------------------------------------------------
        // PHASE 5: Count Components with hasIncoming == false
        // --------------------------------------------------------------------
        int zeroIndegreeCount = 0;
        for (int c = 0; c < numSCCs; ++c) {
            if (!hasIncoming[c]) {
                zeroIndegreeCount++;
            }
        }

        return zeroIndegreeCount;
    }

    /**
     * @brief Detailed decomposition returning both the count and representative
     *        nodes from each source SCC (the minimal set of seed vertices to reach all nodes).
     */
    pair<int, vector<int>> getSourceSCCRepresentatives(int V, const vector<vector<int>>& adj) {
        if (V == 0) return {0, {}};

        // Phase 1
        stack<int> finishStack;
        vector<bool> visited(V, false);
        for (int i = 0; i < V; ++i) {
            if (!visited[i]) dfsFinishOrder(i, adj, visited, finishStack);
        }

        // Phase 2
        vector<vector<int>> adjT(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) adjT[v].push_back(u);
        }

        // Phase 3
        vector<int> compId(V, -1);
        vector<int> compRepresentative;
        int numSCCs = 0;

        while (!finishStack.empty()) {
            int node = finishStack.top();
            finishStack.pop();

            if (compId[node] == -1) {
                compRepresentative.push_back(node);
                dfsAssignComponent(node, adjT, compId, numSCCs);
                numSCCs++;
            }
        }

        // Phase 4
        vector<bool> hasIncoming(numSCCs, false);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                if (compId[u] != compId[v]) {
                    hasIncoming[compId[v]] = true;
                }
            }
        }

        // Phase 5
        vector<int> sourceNodes;
        for (int c = 0; c < numSCCs; ++c) {
            if (!hasIncoming[c]) {
                sourceNodes.push_back(compRepresentative[c]);
            }
        }

        return {static_cast<int>(sourceNodes.size()), sourceNodes};
    }
};

// ============================================================================
// OPTIMAL COMPANION: Tarjan's Single-Pass Algorithm + In-Degree Counting
// ============================================================================
namespace OptimalApproaches {

class TarjanSolution {
private:
    int timer;
    int numSCCs;

    void dfsTarjan(int u, const vector<vector<int>>& adj,
                   vector<int>& tin, vector<int>& low,
                   vector<bool>& inStack, stack<int>& st,
                   vector<int>& compId) {
        tin[u] = low[u] = ++timer;
        st.push(u);
        inStack[u] = true;

        for (int v : adj[u]) {
            if (tin[v] == 0) {
                // Tree edge: visit unvisited child
                dfsTarjan(v, adj, tin, low, inStack, st, compId);
                low[u] = min(low[u], low[v]);
            } else if (inStack[v]) {
                // Back edge: neighbor is still in current active SCC recursion stack
                low[u] = min(low[u], tin[v]);
            }
        }

        // Root of an SCC found
        if (tin[u] == low[u]) {
            while (true) {
                int node = st.top();
                st.pop();
                inStack[node] = false;
                compId[node] = numSCCs;
                if (node == u) break;
            }
            numSCCs++;
        }
    }

public:
    /**
     * @brief Computes in-degree 0 SCC count using Tarjan's single-pass algorithm.
     * Avoids constructing the transposed graph G^T, saving memory.
     */
    int countZeroIndegreeSCCs(int V, const vector<vector<int>>& adj) {
        if (V == 0) return 0;

        timer = 0;
        numSCCs = 0;
        vector<int> tin(V, 0);
        vector<int> low(V, 0);
        vector<bool> inStack(V, false);
        stack<int> st;
        vector<int> compId(V, -1);

        for (int i = 0; i < V; ++i) {
            if (tin[i] == 0) {
                dfsTarjan(i, adj, tin, low, inStack, st, compId);
            }
        }

        // Inter-SCC edge evaluation
        vector<bool> hasIncoming(numSCCs, false);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                if (compId[u] != compId[v]) {
                    hasIncoming[compId[v]] = true;
                }
            }
        }

        int zeroIndegreeCount = 0;
        for (int c = 0; c < numSCCs; ++c) {
            if (!hasIncoming[c]) {
                zeroIndegreeCount++;
            }
        }

        return zeroIndegreeCount;
    }
};

} // namespace OptimalApproaches

// ============================================================================
// VERIFICATION TEST SUITE
// ============================================================================
void runTests() {
    Solution kosarajuSolver;
    OptimalApproaches::TarjanSolution tarjanSolver;

    // ------------------------------------------------------------------------
    // Test 1: Single Directed Cycle
    // 0 -> 1 -> 2 -> 0
    // Entire graph forms 1 SCC. In condensation DAG: 1 node, 0 edges.
    // In-degree == 0 count = 1.
    // ------------------------------------------------------------------------
    {
        int V = 3;
        vector<vector<int>> adj(V);
        adj[0].push_back(1);
        adj[1].push_back(2);
        adj[2].push_back(0);

        int ansKosaraju = kosarajuSolver.countZeroIndegreeSCCs(V, adj);
        int ansTarjan = tarjanSolver.countZeroIndegreeSCCs(V, adj);
        assert(ansKosaraju == 1);
        assert(ansTarjan == 1);
        cout << "[PASS] Test 1: Single Directed Cycle -> 1 source SCC\n";
    }

    // ------------------------------------------------------------------------
    // Test 2: Standard DAG with 1 Source Node
    // 0 -> 1, 0 -> 2, 1 -> 3, 2 -> 3
    // Every node is its own SCC (4 SCCs).
    // In-degrees in DAG: node 0: 0, node 1: 1, node 2: 1, node 3: 2.
    // In-degree == 0 count = 1 (node 0).
    // ------------------------------------------------------------------------
    {
        int V = 4;
        vector<vector<int>> adj(V);
        adj[0].push_back(1);
        adj[0].push_back(2);
        adj[1].push_back(3);
        adj[2].push_back(3);

        int ansKosaraju = kosarajuSolver.countZeroIndegreeSCCs(V, adj);
        int ansTarjan = tarjanSolver.countZeroIndegreeSCCs(V, adj);
        assert(ansKosaraju == 1);
        assert(ansTarjan == 1);
        cout << "[PASS] Test 2: Diamond DAG -> 1 source SCC\n";
    }

    // ------------------------------------------------------------------------
    // Test 3: Multiple Independent Cycles (Disconnected Graph)
    // Cycle 1: 0 <-> 1
    // Cycle 2: 2 <-> 3
    // Condensation DAG has 2 isolated SCCs, both in-degree 0.
    // Count = 2.
    // ------------------------------------------------------------------------
    {
        int V = 4;
        vector<vector<int>> adj(V);
        adj[0].push_back(1);
        adj[1].push_back(0);
        adj[2].push_back(3);
        adj[3].push_back(2);

        int ansKosaraju = kosarajuSolver.countZeroIndegreeSCCs(V, adj);
        int ansTarjan = tarjanSolver.countZeroIndegreeSCCs(V, adj);
        assert(ansKosaraju == 2);
        assert(ansTarjan == 2);
        cout << "[PASS] Test 3: Two Disconnected Cycles -> 2 source SCCs\n";
    }

    // ------------------------------------------------------------------------
    // Test 4: Two Source SCCs Pointing into One Common Sink SCC
    // SCC A: 0 <-> 1
    // SCC B: 2 <-> 3
    // SCC C: 4 <-> 5
    // Edges: 1 -> 4 (SCC A -> SCC C), 3 -> 5 (SCC B -> SCC C).
    // Condensation graph: SCC A and SCC B have in-degree 0; SCC C has in-degree 2.
    // Count = 2.
    // ------------------------------------------------------------------------
    {
        int V = 6;
        vector<vector<int>> adj(V);
        // SCC A
        adj[0].push_back(1);
        adj[1].push_back(0);
        // SCC B
        adj[2].push_back(3);
        adj[3].push_back(2);
        // SCC C
        adj[4].push_back(5);
        adj[5].push_back(4);
        // Inter-SCC bridges
        adj[1].push_back(4);
        adj[3].push_back(5);

        int ansKosaraju = kosarajuSolver.countZeroIndegreeSCCs(V, adj);
        int ansTarjan = tarjanSolver.countZeroIndegreeSCCs(V, adj);
        assert(ansKosaraju == 2);
        assert(ansTarjan == 2);

        auto repInfo = kosarajuSolver.getSourceSCCRepresentatives(V, adj);
        assert(repInfo.first == 2);
        cout << "[PASS] Test 4: Two Source SCCs converging to Sink -> 2 source SCCs\n";
    }

    // ------------------------------------------------------------------------
    // Test 5: Linear Chain of SCCs
    // SCC 1: 0 <-> 1 -> SCC 2: 2 <-> 3 -> SCC 3: 4 <-> 5
    // Condensation: SCC 1 -> SCC 2 -> SCC 3.
    // Only SCC 1 has in-degree 0. Count = 1.
    // ------------------------------------------------------------------------
    {
        int V = 6;
        vector<vector<int>> adj(V);
        adj[0].push_back(1); adj[1].push_back(0);
        adj[2].push_back(3); adj[3].push_back(2);
        adj[4].push_back(5); adj[5].push_back(4);
        adj[1].push_back(2);
        adj[3].push_back(4);

        int ansKosaraju = kosarajuSolver.countZeroIndegreeSCCs(V, adj);
        int ansTarjan = tarjanSolver.countZeroIndegreeSCCs(V, adj);
        assert(ansKosaraju == 1);
        assert(ansTarjan == 1);
        cout << "[PASS] Test 5: Linear Chain of SCCs -> 1 source SCC\n";
    }

    // ------------------------------------------------------------------------
    // Test 6: Single Isolated Vertex
    // V = 1, E = 0.
    // 1 SCC, in-degree 0. Count = 1.
    // ------------------------------------------------------------------------
    {
        int V = 1;
        vector<vector<int>> adj(1);

        int ansKosaraju = kosarajuSolver.countZeroIndegreeSCCs(V, adj);
        int ansTarjan = tarjanSolver.countZeroIndegreeSCCs(V, adj);
        assert(ansKosaraju == 1);
        assert(ansTarjan == 1);
        cout << "[PASS] Test 6: Single Isolated Vertex -> 1 source SCC\n";
    }

    // ------------------------------------------------------------------------
    // Test 7: Multi-edges Between Different SCCs and Self-Loops
    // 0 <-> 1 (SCC 0 with self-loop on 0)
    // 2 (SCC 1 with self-loop)
    // Two edges from SCC 0 to SCC 1: 0 -> 2 and 1 -> 2.
    // Multi-edges should not corrupt in-degree 0 classification.
    // Count = 1 (SCC 0 is source, SCC 1 has incoming edges).
    // ------------------------------------------------------------------------
    {
        int V = 3;
        vector<vector<int>> adj(V);
        adj[0].push_back(0); // Self loop
        adj[0].push_back(1);
        adj[1].push_back(0);
        adj[2].push_back(2); // Self loop
        adj[0].push_back(2); // Edge 1 into SCC 1
        adj[1].push_back(2); // Edge 2 into SCC 1

        int ansKosaraju = kosarajuSolver.countZeroIndegreeSCCs(V, adj);
        int ansTarjan = tarjanSolver.countZeroIndegreeSCCs(V, adj);
        assert(ansKosaraju == 1);
        assert(ansTarjan == 1);
        cout << "[PASS] Test 7: Multi-edges and Self-loops -> 1 source SCC\n";
    }

    // ------------------------------------------------------------------------
    // Test 8: Empty Graph
    // V = 0, E = 0. Count = 0.
    // ------------------------------------------------------------------------
    {
        int V = 0;
        vector<vector<int>> adj(0);

        int ansKosaraju = kosarajuSolver.countZeroIndegreeSCCs(V, adj);
        int ansTarjan = tarjanSolver.countZeroIndegreeSCCs(V, adj);
        assert(ansKosaraju == 0);
        assert(ansTarjan == 0);
        cout << "[PASS] Test 8: Empty Graph -> 0 source SCCs\n";
    }

    cout << "\nAll 8 unit verification tests PASSED successfully!\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    runTests();

    return 0;
}
