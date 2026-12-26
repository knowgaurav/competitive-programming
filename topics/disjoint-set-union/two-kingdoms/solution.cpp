#include <bits/stdc++.h>
using namespace std;

long double PI = acos(-1.0);
const long double EPS = 1e-9;
const long long INF = 1e18;
const int MAXN = 1e6 + 1;

// clang-format off
#define int long long
#define endl '\n'
#define MOD 1'000'000'007
#define F first
#define S second
#define pb push_back
// clang-format on

int dx[] = {0, 1, 0, -1}; // Fixed: removed diagonals for 4-connectivity
int dy[] = {1, 0, -1, 0};

typedef vector<int> vi;
typedef vector<vi> vvi;

inline void init()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
}

int N, M;
vvi board;
vvi cellIds;
int totalIds;
unordered_map<int, int> node_size; // Renamed to avoid ambiguity
unordered_map<int, int> nodeColor;

// Global visited array with type
bool visited[MAXN];
set<pair<int, int>> alreadyVisitedEdges;

void dfs(int i, int j, int &currColor, int &currColorId, int &currCount)
{
    if (i < 0 || j < 0 || i >= N || j >= M || board[i][j] != currColor || cellIds[i][j] != -1)
    {
        return;
    }

    currCount++;
    cellIds[i][j] = currColorId;

    for (int k = 0; k < 4; k++)
    {
        int newI = i + dx[k];
        int newJ = j + dy[k];

        dfs(newI, newJ, currColor, currColorId, currCount);
    }
}

void markIds()
{
    int currColorId = 0;

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M; j++)
        {
            if (cellIds[i][j] == -1)
            {
                int currColor = board[i][j];
                int currCount = 0;

                dfs(i, j, currColor, currColorId, currCount);

                node_size[currColorId] = currCount;
                nodeColor[currColorId] = currColor;

                currColorId++;
            }
        }
    }

    totalIds = currColorId;
}

vvi adjList;

void buildAdjacency()
{
    adjList.assign(totalIds, vi());

    // Horizontal
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < M - 1; j++)
        {
            if (cellIds[i][j] != cellIds[i][j + 1])
            {
                adjList[cellIds[i][j]].push_back(cellIds[i][j + 1]);
                adjList[cellIds[i][j + 1]].push_back(cellIds[i][j]);
            }
        }
    }

    // Vertical
    for (int j = 0; j < M; j++)
    {
        for (int i = 0; i < N - 1; i++)
        {
            if (cellIds[i][j] != cellIds[i + 1][j])
            {
                adjList[cellIds[i][j]].push_back(cellIds[i + 1][j]);
                adjList[cellIds[i + 1][j]].push_back(cellIds[i][j]);
            }
        }
    }

    for (auto &it : adjList)
    {
        sort(it.begin(), it.end());
        auto new_end = unique(it.begin(), it.end());
        it.erase(new_end, it.end());
    }
}

void solve()
{
    cin >> N >> M;
    board.assign(N, vi(M, 0));
    cellIds.assign(N, vi(M, -1));

    for (auto &row : board)
    {
        for (auto &cell : row)
        {
            cin >> cell;
        }
    }

    markIds();
    buildAdjacency();

    int maxConnectedSet = 0;

    // Base case: single color component
    for (int i = 0; i < totalIds; i++)
    {
        maxConnectedSet = max(maxConnectedSet, node_size[i]);
    }

    alreadyVisitedEdges.clear(); // Fixed: use clear()

    for (int u = 0; u < totalIds; u++)
    {
        for (int neighbour : adjList[u])
        {

            // Fixed: Variable naming and logic
            int min_node = min(u, neighbour);
            int max_node = max(u, neighbour);

            if (alreadyVisitedEdges.count({min_node, max_node}))
            {
                continue;
            }

            int colorU = nodeColor[u];
            int colorV = nodeColor[neighbour];

            int currComponentSize = 0;
            queue<int> q;
            vector<int> currVisitedNodes;

            visited[u] = true;
            q.push(u);
            currVisitedNodes.push_back(u);

            while (!q.empty())
            {
                int curr = q.front();
                q.pop();

                currComponentSize += node_size[curr];

                for (int nextNode : adjList[curr])
                {
                    int nextNodeColor = nodeColor[nextNode];

                    // Fixed: Logic Error. Continue only if color matches NEITHER U nor V.
                    // Was: (A != B || A != C) which is always true.
                    if (nextNodeColor != colorU && nextNodeColor != colorV)
                    {
                        continue;
                    }

                    int minNext = min(curr, nextNode);
                    int maxNext = max(curr, nextNode);

                    alreadyVisitedEdges.insert({minNext, maxNext});

                    if (!visited[nextNode])
                    {
                        visited[nextNode] = true;
                        currVisitedNodes.push_back(nextNode);
                        q.push(nextNode);
                    }
                }
            }

            maxConnectedSet = max(maxConnectedSet, currComponentSize);

            // Rollback
            for (int node : currVisitedNodes)
            {
                visited[node] = false;
            }
        }
    }

    cout << maxConnectedSet << endl;
}

int32_t main()
{
    init();
    int t = 1;
    // cin >> t;

    for (int i = 0; i < t; i++)
    {
        solve();
    }

    return 0;
}
