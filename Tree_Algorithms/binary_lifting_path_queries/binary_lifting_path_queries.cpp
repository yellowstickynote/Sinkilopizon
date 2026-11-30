struct PathLifting {
    int n, LOG, root;
    vector<vector<int>> up;
    vector<vector<long long>> path_max, path_min, path_sum;
    vector<int> depth;
    vector<long long> node_val; // weight of edge connecting node to its parent
    vector<vector<pair<int,long long>>> adj; // {neighbor, edge_weight}

    static constexpr long long INF = 1e18;

    PathLifting(int n, int root = 0)
        : n(n), LOG(1), root(root), depth(n, 0), node_val(n, 0), adj(n) {
        while ((1 << LOG) <= n) ++LOG;
        up.assign(LOG, vector<int>(n, root));
        path_max.assign(LOG, vector<long long>(n, -INF));
        path_min.assign(LOG, vector<long long>(n, INF));
        path_sum.assign(LOG, vector<long long>(n, 0));
    }

    void add_edge(int u, int v, long long w = 0) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    void build() {
        for (int i = 0; i < n; ++i) up[0][i] = i;
        fill(depth.begin(), depth.end(), 0);
        vector<bool> visited(n, false);
        function<void(int,int,long long)> dfs = [&](int u, int p, long long w) {
            visited[u] = true;
            node_val[u] = w;
            up[0][u] = p;
            path_max[0][u] = path_min[0][u] = w;
            path_sum[0][u] = w;
            for (auto [v, ew] : adj[u]) {
                if (!visited[v]) {
                    depth[v] = depth[u] + 1;
                    dfs(v, u, ew);
                }
            }
        };
        dfs(root, root, 0);
        for (int k = 1; k < LOG; ++k) {
            for (int v = 0; v < n; ++v) {
                int mid = up[k-1][v];
                up[k][v] = up[k-1][mid];
                path_max[k][v] = max(path_max[k-1][v], path_max[k-1][mid]);
                path_min[k][v] = min(path_min[k-1][v], path_min[k-1][mid]);
                path_sum[k][v] = path_sum[k-1][v] + path_sum[k-1][mid];
            }
        }
    }

    int lca(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        for (int k = 0; k < LOG; ++k)
            if ((diff >> k) & 1) u = up[k][u];
        if (u == v) return u;
        for (int k = LOG - 1; k >= 0; --k)
            if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
        return up[0][u];
    }

    // Lift u by 2^k steps, accumulating aggregates into result variables
    struct Agg { long long mx = -INF, mn = INF, sm = 0; };

    Agg lift(int u, int steps) {
        Agg res;
        for (int k = 0; k < LOG; ++k) {
            if ((steps >> k) & 1) {
                res.mx = max(res.mx, path_max[k][u]);
                res.mn = min(res.mn, path_min[k][u]);
                res.sm += path_sum[k][u];
                u = up[k][u];
            }
        }
        return res;
    }

    long long max_on_path(int u, int v) {
        int l = lca(u, v);
        Agg a = lift(u, depth[u] - depth[l]);
        Agg b = lift(v, depth[v] - depth[l]);
        return max(a.mx, b.mx);
    }

    long long min_on_path(int u, int v) {
        int l = lca(u, v);
        Agg a = lift(u, depth[u] - depth[l]);
        Agg b = lift(v, depth[v] - depth[l]);
        return min(a.mn, b.mn);
    }

    long long sum_on_path(int u, int v) {
        int l = lca(u, v);
        Agg a = lift(u, depth[u] - depth[l]);
        Agg b = lift(v, depth[v] - depth[l]);
        return a.sm + b.sm;
    }

    // Returns k-th ancestor of u (0-indexed), or -1 if k > depth[u]
    int kth_ancestor(int u, int k) {
        if (k > depth[u]) return -1;
        for (int i = 0; i < LOG; ++i)
            if ((k >> i) & 1) u = up[i][u];
        return u;
    }
};
