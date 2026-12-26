/**
 * ============================================================================
 * Problem: Articulation Points (Cut Vertices) & Component Impact Analysis
 * Algorithm: Tarjan's Bridge/Cut-Vertex DFS + Tree Edge / Back Edge Decomposition
 * 
 * Core Concept:
 * An articulation point (or cut vertex) is any vertex whose removal strictly
 * increases the number of connected components in an undirected graph.
 * 
 * Key Invariants:
 * 1. tin[u]: Entry/discovery time of vertex u in the DFS spanning tree.
 * 2. low[u]: Lowest discovery time reachable from u via at most one back-edge
 *            from u's DFS subtree to an ancestor of u.
 * 3. Non-Root AP Condition: For any DFS tree edge u -> v, if low[v] >= tin[u],
 *    it means the subtree rooted at v has NO back-edge reaching strictly above u.
 *    Therefore, deleting u leaves subtree v completely stranded!
 * 4. Root AP Condition: If u is the DFS root (par == 0), low[v] >= tin[u] is
 *    trivially always true (since tin[root] = 0). Thus, root is an AP iff it
 *    has >= 2 independent DFS children.
 * 5. Component Impact (extras[u]): Counts the number of independent disconnected
 *    components formed if vertex u is removed from the graph.
 * 6. Product of Component Sizes (prod[u]): Computes the product of the sizes
 *    of all disconnected components formed upon removing vertex u.
 * ============================================================================
 */

#include<bits/stdc++.h>
#define int long long
#define vi vector<int>
#define endl '\n'
using namespace std;
 
// Global graph variables
int n, m;
int timer;
int totalCompo;
vector<vi> g;
vi extras; // stores the number of resulting components after removing a node
vi tin, low;
vi vis;
vi AP;
vi subtree;
vi parent;
vi prod;

/**
 * First DFS pass: Computes DFS tree parent pointers and subtree sizes.
 * subtree[node] = 1 + sum(subtree[v]) for all DFS tree children v.
 */
void subtreefinder(int node, int par){
    vis[node] = 1;
    parent[node] = par; 
    int st = 1;
    for(auto v : g[node]){
        if(!vis[v]){
            subtreefinder(v, node);
            st += subtree[v];
        }
    }
    subtree[node] = st;
}

/**
 * Main Tarjan DFS traversal to detect Articulation Points (Cut Vertices)
 * and calculate the number of disconnected components formed upon node removal.
 */
void dfs(int node, int par){
    vis[node] = 1;
    tin[node] = low[node] = timer++;
    int child = 0;
    vi childnodes;

    for(auto v : g[node]){
        if(v == par) continue; // Skip edge leading back to direct parent in DFS tree

        if(vis[v]){
            // Back-edge to an ancestor: update low[node] using tin[v]
            // We use tin[v] rather than low[v] because a back-edge is a single hop
            low[node] = min(low[node], tin[v]);
        }else{
            // Forward / Tree-edge into unvisited neighbor
            childnodes.push_back(v); // store unvisited children for component impact accounting
            dfs(v, node);
            low[node] = min(low[node], low[v]); // Propagate lowest reachable ancestor upward

            // Non-root Articulation Point condition:
            // If child v cannot reach any ancestor above node (low[v] >= tin[node]),
            // then removing 'node' disconnects child subtree v from the rest of the graph.
            if(low[v] >= tin[node] && par != 0){
                if(AP.empty() || AP.back() != node)
                    AP.push_back(node);
            }
            child++;
        }
    }

    // Component Impact Calculation:
    // If root (par == 0), removing root breaks the component into 'child' subtrees.
    if(par == 0){
        extras[node] = child;
    }else{
        // For non-root, start with base 1 (the remaining graph through parent/ancestors).
        // Each child branch that cannot reach above 'node' splits off as a new component.
        for(auto ch : childnodes){
            if(low[ch] >= tin[node]){ 
                // the children that satisfy the AP condition will increase the # components
                extras[node]++;
            }
        }
    }

    // Root Articulation Point condition:
    // Root is an articulation point if and only if it has >= 2 children in the DFS tree.
    if(par == 0 && child > 1){
        AP.push_back(node);
    }
}

void solve(){
    cin >> n >> m;
    g.resize(n + 1);
    vis.assign(n + 1, 0);
    tin.assign(n + 1, 0);
    low.assign(n + 1, 0);
    parent.assign(n + 1, 0);
    prod.assign(n + 1, n - 1);
    extras.assign(n + 1, 1);
    subtree.assign(n + 1, 0);
    
    timer = 0;
    totalCompo = 0;

    for(int i = 0; i < m; i++){
        int a, b; cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    // Pass 1: find subtree sizes and parent relationships
    subtreefinder(1, 0);

    //! dont forget to reassign vis array before pass 2
    vis.assign(n + 1, 0);
    for(int i = 1; i <= n; i++){
        if(!vis[i]){
            totalCompo++;
            dfs(i, 0);
        }
    }

    // Calculate product of component sizes formed after removing each articulation point
    for(auto nn : AP){
        int p = 1;
        // The remaining component above nn (connected via ancestors to root)
        if(nn != 1){
            p = p * (subtree[1] - subtree[nn]);
        }
        // Each child subtree branching below nn
        for(auto v : g[nn]){
            if(v != parent[nn]){
                p = p * subtree[v];
            }
        }
        prod[nn] = p;
    }

    cout << "APs " << endl;
    for(int i = 0; i < AP.size(); i++){
        cout << AP[i] << " ";
    }
    cout << endl;

    cout << "subtrees " << endl;
    for(int i = 1; i <= n; i++){
        cout << subtree[i] << " ";
    }
    cout << endl;

    for(int i = 1; i <= n; i++){
        cout << i << " ";
    }
    cout << endl;

    cout << "Extras: " << endl;
    for(int i = 1; i <= n; i++){
        cout << extras[i] << " ";
    }
    cout << endl;

    cout << "Product of components " << endl;
    for(int i = 1; i <= n; i++){
        cout << prod[i] << " ";
    }
    cout << endl;
}
 
signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    // int t; cin >> t; while(t-- > 0)
    solve();
    return 0;
}
