// Kuhn's algorithm for maximum bipartite matching.
// Left nodes: 0..n-1, Right nodes: 0..m-1.
struct BipartiteMatching {
    int n, m;
    vector<vector<int>> adj;
    vector<int> match_l, match_r;
    vector<bool> used;

    BipartiteMatching(int n, int m) : n(n), m(m), adj(n), match_l(n, -1), match_r(m, -1) {}

    void add_edge(int u, int v) {
        adj[u].push_back(v);
    }

    bool dfs(int u) {
        for (int v : adj[u]) {
            if (!used[v]) {
                used[v] = true;
                if (match_r[v] == -1 || dfs(match_r[v])) {
                    match_l[u] = v;
                    match_r[v] = u;
                    return true;
                }
            }
        }
        return false;
    }

    // Returns the size of the maximum matching.
    // After run(): match_l[u] = matched right node (-1 if unmatched)
    //              match_r[v] = matched left node  (-1 if unmatched)
    int run() {
        int result = 0;
        for (int u = 0; u < n; u++) {
            used.assign(m, false);
            if (dfs(u)) result++;
        }
        return result;
    }
};
