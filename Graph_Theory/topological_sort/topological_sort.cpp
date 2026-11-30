struct TopologicalSort {
    int n;
    vector<vector<int>> adj;
    vector<int> indeg;

    TopologicalSort(int n) : n(n), adj(n), indeg(n, 0) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
        indeg[v]++;
    }

    // Kahn's algorithm (BFS). Returns empty vector if cycle detected.
    vector<int> run() {
        vector<int> order;
        queue<int> q;
        for (int i = 0; i < n; i++) if (indeg[i] == 0) q.push(i);
        vector<int> deg = indeg;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : adj[u]) {
                if (--deg[v] == 0) q.push(v);
            }
        }
        if ((int)order.size() != n) return {}; // cycle
        return order;
    }

    // DFS-based topological sort. Returns empty vector if cycle detected.
    vector<int> run_dfs() {
        vector<int> order;
        // color: 0=unvisited, 1=in-stack, 2=done
        vector<int> color(n, 0);
        bool has_cycle = false;

        function<void(int)> dfs = [&](int u) {
            if (has_cycle) return;
            color[u] = 1;
            for (int v : adj[u]) {
                if (color[v] == 1) { has_cycle = true; return; }
                if (color[v] == 0) dfs(v);
            }
            color[u] = 2;
            order.push_back(u);
        };

        for (int i = 0; i < n; i++) if (color[i] == 0) dfs(i);
        if (has_cycle) return {};
        reverse(order.begin(), order.end());
        return order;
    }
};
