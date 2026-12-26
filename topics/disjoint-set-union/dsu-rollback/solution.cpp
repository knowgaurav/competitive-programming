#include <bits/stdc++.h>
using namespace std;

struct Change
{
    int child;
    int par;
    bool rank_increased;
};

struct DSU_with_rollback
{
    vector<int> parent;
    vector<int> rank;
    vector<int> size;
    int total_comp;

    stack<Change> changes;

    DSU_with_rollback(int n)
    {
        parent.resize(n + 1);
        rank.assign(n + 1, 1);
        size.assign(n + 1, 1);
        total_comp = n;
        for (int i = 0; i <= n; i++)
            parent[i] = i;
    }

    int find(int u)
    {
        if (parent[u] == u)
        {
            return u;
        }
        return find(parent[u]);
    }

    bool merge(int a, int b)
    {
        int par_a = find(a), par_b = find(b);

        if (par_a == par_b)
            return false;

        Change change;

        if (rank[par_a] >= rank[par_b])
        {
            change.child = par_b;
            change.par = par_a;
            change.rank_increased = false;
            parent[par_b] = par_a;
            size[par_a] += size[par_b];
            if (rank[par_a] == rank[par_b])
            {
                change.rank_increased = true;
                rank[par_a]++;
            }
        }
        else
        {
            change.child = par_a;
            change.par = par_b;
            change.rank_increased = false;
            parent[par_a] = par_b;
            size[par_b] += size[par_a];
        }
        total_comp--;
        changes.push(change);
        return true;
    }

    bool rollback()
    {
        if (changes.empty())
        {
            return false;
        }

        Change last_change = changes.top();
        changes.pop();

        int child = last_change.child;
        int par = last_change.par;
        bool rank_increased = last_change.rank_increased;

        parent[child] = child;

        if (rank_increased)
        {
            rank[par]--;
        }

        size[par] -= size[child];
        total_comp++;

        return true;
    }

    int get_distinct_components_count()
    {
        return total_comp;
    }

    int get_component_size(int u)
    {
        int par = find(u);
        return size[par];
    }
};

int main()
{
    int N, Q;
    cin >> N >> Q;
    DSU_with_rollback dsu(N);
    for (int i = 1; i <= Q; i++)
    {
        int type;
        cin >> type;
        if (type == 1)
        {
            int u, v;
            cin >> u >> v;
            bool success = dsu.merge(u, v);
            if (success)
            {
                cout << "Merged successfully!" << '\n';
            }
            else
            {
                cout << "already in same component!" << '\n';
            }
        }
        else if (type == 2)
        {
            bool success = dsu.rollback();
            if (success)
            {
                cout << "Rolled back successfully!" << '\n';
            }
            else
            {
                cout << "This is version 0 can't roll back!" << '\n';
            }
        }
        else if (type == 3)
        {
            int node;
            cin >> node;
            cout << "Component size of node: " << node << " is:" << dsu.get_component_size(node) << '\n';
        }
        else if (type == 4)
        {
            cout << "total distinct components are: " << dsu.get_distinct_components_count() << '\n';
        }
    }

    return 0;
}
