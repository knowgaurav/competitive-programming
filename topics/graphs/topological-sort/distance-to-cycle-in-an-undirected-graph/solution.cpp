#include <vector>
#include <queue>
#include <climits>

using namespace std;

class Solution {
public:
    int N;
    vector<vector<int>> adj_list;
    vector<bool> in_cycle;

    // Phase 1: Kahn's leaf-peeling (topological sort style on undirected graph)
    // Repeatedly prune degree-1 nodes (leaves of attached trees/branches).
    // The nodes remaining with degree >= 2 form the unique cycle.
    void peel_cycle(){
        vector<int> in_degree(N, 0);

        for(int i=0; i<N; i++){
            for(int neighbour : adj_list[i]){
                in_degree[i] += 1;
            }
        }

        queue<int> q;

        // Leaf nodes (degree == 1) cannot be part of any cycle
        for(int i=0; i<N; i++){
            if(in_degree[i] == 1){
                q.push(i);
                in_cycle[i] = false;
            }
        }

        // Iteratively peel leaves layer-by-layer
        while(!q.empty()){
            int curr = q.front();
            q.pop();

            for(int &neighbour : adj_list[curr]){
                in_degree[neighbour] -= 1;

                if(in_degree[neighbour] == 1){
                    q.push(neighbour);
                    in_cycle[neighbour] = false;
                }
            }
        }
    }

    // LeetCode 2204: Distance to a Cycle in Undirected Graph
    // Calculates shortest distance from every node to the single cycle in the graph.
    vector<int> distanceToCycle(int n, vector<vector<int>>& edges) {
        this->N = n;

        in_cycle.assign(N, true);
        adj_list.assign(N, vector<int>());

        for(auto &edge : edges){
            int u = edge[0], v = edge[1];
            adj_list[u].push_back(v);
            adj_list[v].push_back(u);
        }

        // Identify which nodes belong to the cycle
        peel_cycle();

        // Phase 2: Multi-source BFS starting from all cycle nodes (distance = 0)
        queue<int> q;
        vector<int> dist(N, INT_MAX);

        for(int i=0; i<N; i++){
            if(in_cycle[i]){
                q.push(i);
                dist[i] = 0;
            }
        }

        // Propagate minimum distance outward along tree branches
        while(!q.empty()){
            int curr = q.front();
            q.pop();

            for(int neighbour : adj_list[curr]){
                if(dist[neighbour] > dist[curr] + 1){
                    dist[neighbour] = dist[curr] + 1;
                    q.push(neighbour);
                }
            }
        }

        return dist;
    }
};
