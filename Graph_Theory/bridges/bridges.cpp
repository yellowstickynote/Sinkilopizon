struct Bridges {
    int n, timer = 0;
    vector<vector<pair<int, int>>> adj; // {neighbor, edge_id}
    vector<pair<int, int>> edges, bridges;
    vector<bool> visited, is_bridge;
    vector<int> tin, low, comp_id;
    vector<vector<int>> tree; // bridge-block tree (2-edge-connected components)

    Bridges(int n) : n(n), adj(n) {}

    void add_edge(int u, int v) {
        int id = (int)edges.size();
        edges.push_back({u, v});
        adj[u].push_back({v, id});
        adj[v].push_back({u, id});
    }

    void dfs(int v, int pe = -1) {
        visited[v] = true;
        tin[v] = low[v] = timer++;
        for (auto [to, id] : adj[v]) {
            if (id == pe) continue;
            if (visited[to]) {
                low[v] = min(low[v], tin[to]);
            } else {
                dfs(to, id);
                low[v] = min(low[v], low[to]);
                if (low[to] > tin[v]) {
                    is_bridge[id] = true;
                    bridges.push_back(edges[id]);
                }
            }
        }
    }

    void find_bridges() {
        timer = 0;
        visited.assign(n, false);
        tin.assign(n, -1);
        low.assign(n, -1);
        is_bridge.assign(edges.size(), false);
        bridges.clear();
        for (int i = 0; i < n; i++)
            if (!visited[i]) dfs(i);
    }

    // Builds 2-edge-connected components (comp_id) and bridge tree; returns component count
    int build_bridge_tree() {
        find_bridges();
        comp_id.assign(n, -1);
        int comps = 0;
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (comp_id[i] != -1) continue;
            comp_id[i] = comps;
            q.push(i);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (auto [v, id] : adj[u]) {
                    if (!is_bridge[id] && comp_id[v] == -1) {
                        comp_id[v] = comps;
                        q.push(v);
                    }
                }
            }
            comps++;
        }
        tree.assign(comps, {});
        for (int id = 0; id < (int)edges.size(); id++) {
            if (is_bridge[id]) {
                int cu = comp_id[edges[id].first];
                int cv = comp_id[edges[id].second];
                tree[cu].push_back(cv);
                tree[cv].push_back(cu);
            }
        }
        return comps;
    }
};
