// Rerooting DP — Sum of distances from every node to all others
// Phase 1: down[v] = sum of distances from v to all nodes in its subtree (sz[v] nodes)
// Phase 2: ans[v] = total sum of distances from v to ALL nodes in the tree
// ans[v] = down[v] + up[v], where up[v] is the contribution from outside v's subtree

struct RerootingDP {
    int n;
    const vector<vector<int>>& adj;
    vector<int>       sz;    // subtree size
    vector<long long> down;  // sum of distances to nodes inside subtree
    vector<long long> ans;   // final answer for each root

    RerootingDP(const vector<vector<int>>& adj)
        : n(adj.size()), adj(adj), sz(n), down(n, 0), ans(n, 0) {}

    // Phase 1: compute sz[v] and down[v] (rooted at 0)
    void dfs1(int v, int p) {
        sz[v] = 1;
        for (int u : adj[v]) {
            if (u == p) continue;
            dfs1(u, v);
            sz[v]  += sz[u];
            down[v] += down[u] + sz[u];  // each node in u's subtree is 1 edge farther
        }
    }

    // Phase 2: propagate ans downward
    // ans[v] is already set before the call; compute children's ans from it
    void dfs2(int v, int p) {
        for (int u : adj[v]) {
            if (u == p) continue;
            // When we re-root to u:
            // - nodes in u's subtree: sz[u] nodes, each 1 step closer  → subtract sz[u]
            // - nodes outside u's subtree: (n - sz[u]) nodes, each 1 step farther → add (n - sz[u])
            ans[u] = ans[v] - sz[u] + (n - sz[u]);
            dfs2(u, v);
        }
    }

    // Returns ans[v] = sum of distances from v to every other node, for all v
    vector<long long> solve() {
        dfs1(0, -1);
        ans[0] = down[0];   // root's answer equals its own down value
        dfs2(0, -1);
        return ans;
    }
};
