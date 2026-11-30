struct BipartiteCheck {
    int n;
    vector<vector<int>> adj;
    vector<int> color; // -1 = unvisited, 0 or 1

    // parent[v] = {node, edge_to_v} for cycle reconstruction
    vector<int> par;
    bool is_bipartite;
    int odd_u = -1, odd_v = -1; // endpoints of a cross edge forming odd cycle

    BipartiteCheck(int n) : n(n), adj(n), color(n, -1), par(n, -1), is_bipartite(true) {}

    void add_edge(int u, int v) { // undirected
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Returns true if the graph is bipartite; fills color[]
    bool check() {
        is_bipartite = true;
        fill(color.begin(), color.end(), -1);
        fill(par.begin(), par.end(), -1);
        for (int s = 0; s < n && is_bipartite; ++s) {
            if (color[s] != -1) continue;
            queue<int> q;
            color[s] = 0;
            q.push(s);
            while (!q.empty() && is_bipartite) {
                int u = q.front(); q.pop();
                for (int v : adj[u]) {
                    if (color[v] == -1) {
                        color[v] = 1 - color[u];
                        par[v] = u;
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        is_bipartite = false;
                        odd_u = u;
                        odd_v = v;
                    }
                }
            }
        }
        return is_bipartite;
    }

    // Returns one odd cycle if not bipartite, empty vector otherwise
    // Must call check() first
    vector<int> odd_cycle() {
        if (is_bipartite) return {};

        // Trace back from odd_u and odd_v to their LCA in BFS tree
        vector<int> path_u, path_v;
        unordered_set<int> visited_u;

        int u = odd_u, v = odd_v;
        while (u != -1) { path_u.push_back(u); visited_u.insert(u); u = par[u]; }
        while (v != -1 && !visited_u.count(v)) { path_v.push_back(v); v = par[v]; }

        // v is now the LCA (or -1 if components differ — shouldn't happen)
        int lca = v;
        // Trim path_u to the LCA
        while (path_u.back() != lca) path_u.pop_back();

        // Combine: path_u + reverse(path_v) forms the cycle
        vector<int> cycle = path_u;
        for (int i = (int)path_v.size() - 1; i >= 0; --i)
            cycle.push_back(path_v[i]);
        return cycle;
    }
};
