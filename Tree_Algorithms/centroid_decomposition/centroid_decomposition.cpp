struct CentroidDecomposition {
    const vector<vector<int>>& adj;
    vector<int> dad, sub;
    vector<char> vis;

    CentroidDecomposition(const vector<vector<int>>& adj)
        : adj(adj), dad(adj.size(), -1), sub(adj.size()), vis(adj.size(), 0) {
        if (!adj.empty()) build(0, -1);
    }

    int dfs(int u, int p) {
        sub[u] = 1;
        for (int v : adj[u])
            if (v != p && !vis[v]) sub[u] += dfs(v, u);
        return sub[u];
    }

    int centroid(int u, int p, int n) {
        for (int v : adj[u])
            if (v != p && !vis[v] && sub[v] > n / 2) return centroid(v, u, n);
        return u;
    }

    void build(int u, int p) {
        int c = centroid(u, -1, dfs(u, -1));
        dad[c] = p;
        vis[c] = 1;
        for (int v : adj[c])
            if (!vis[v]) build(v, c);
    }

    int operator[](int i) const { return dad[i]; }
};
