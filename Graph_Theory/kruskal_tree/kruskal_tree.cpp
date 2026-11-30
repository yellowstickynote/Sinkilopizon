// Kruskal Reconstruction Tree (Reachability Tree)
// Nodes 0..n-1 are original leaves; nodes n..nodes-1 represent MST edges.
// Complexities: build O((n + m) log n), lca / bottleneck / max_reachable O(log n).

struct KruskalTree {
    struct Edge { int u, v; long long w; };

    int n, nodes, LOG, timer;
    bool min_mode;
    vector<Edge> edges;
    vector<int> dsu, parent, tin_leaf, tout_leaf, depth, leaf_order;
    vector<vector<int>> children, up;
    vector<long long> val;

    KruskalTree(int n = 0) : n(n) {}

    void add_edge(int u, int v, long long w) {
        edges.push_back({u, v, w});
    }

    int find_dsu(int x) {
        return dsu[x] == x ? x : dsu[x] = find_dsu(dsu[x]);
    }

    void dfs(int v, int p) {
        up[0][v] = p;
        for (int k = 1; k < LOG; k++)
            up[k][v] = up[k - 1][up[k - 1][v]];
        tin_leaf[v] = timer;
        if (v < n) {
            leaf_order.push_back(v);
            timer++;
        } else {
            for (int c : children[v]) {
                depth[c] = depth[v] + 1;
                dfs(c, v);
            }
        }
        tout_leaf[v] = timer;
    }

    // min_bottleneck = true  => sorts ascending (minimizing max edge on path)
    // min_bottleneck = false => sorts descending (maximizing min edge on path)
    void build(bool min_bottleneck = true) {
        min_mode = min_bottleneck;
        sort(edges.begin(), edges.end(), [&](const Edge& a, const Edge& b) {
            return min_mode ? (a.w < b.w) : (a.w > b.w);
        });
        int max_nodes = max<int>(1, 2 * n);
        dsu.resize(max_nodes);
        parent.resize(max_nodes);
        iota(dsu.begin(), dsu.end(), 0);
        iota(parent.begin(), parent.end(), 0);
        children.assign(max_nodes, {});
        val.assign(max_nodes, 0);
        nodes = n;

        for (const auto& e : edges) {
            int ru = find_dsu(e.u);
            int rv = find_dsu(e.v);
            if (ru == rv) continue;
            int id = nodes++;
            val[id] = e.w;
            parent[ru] = parent[rv] = id;
            dsu[ru] = dsu[rv] = dsu[id] = id;
            children[id] = {ru, rv};
        }

        LOG = 1;
        while ((1 << LOG) <= nodes) LOG++;
        up.assign(LOG, vector<int>(nodes, 0));
        tin_leaf.assign(nodes, 0);
        tout_leaf.assign(nodes, 0);
        depth.assign(nodes, 0);
        leaf_order.clear();
        timer = 0;

        for (int i = nodes - 1; i >= 0; i--) {
            if (parent[i] == i) dfs(i, i);
        }
    }

    bool same_component(int u, int v) {
        return find_dsu(u) == find_dsu(v);
    }

    int lca(int u, int v) {
        if (!same_component(u, v)) return -1;
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        for (int k = 0; k < LOG; k++)
            if ((diff >> k) & 1) u = up[k][u];
        if (u == v) return u;
        for (int k = LOG - 1; k >= 0; k--)
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        return up[0][u];
    }

    // Weight of the bottleneck edge on the MST path between u and v
    // Returns 0 if u == v, -1 if disconnected (check same_component if -1 can be a weight)
    long long bottleneck(int u, int v) {
        if (u == v) return 0;
        int w = lca(u, v);
        return w == -1 ? -1 : val[w];
    }

    // Highest ancestor r of u reachable using only edges <= limit (or >= limit if !min_mode)
    // All reachable original nodes lie in leaf_order[tin_leaf[r] .. tout_leaf[r] - 1]
    int max_reachable_ancestor(int u, long long limit) const {
        for (int k = LOG - 1; k >= 0; k--) {
            int p = up[k][u];
            if (p >= n && (min_mode ? val[p] <= limit : val[p] >= limit))
                u = p;
        }
        return u;
    }
};
