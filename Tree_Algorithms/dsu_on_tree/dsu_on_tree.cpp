// DSU on Tree (Small-to-Large / Heavy Child trick)
// Counts distinct colors in each subtree in O(n log n)
// color[v] must be set before calling solve()
// ans[v] will hold the number of distinct colors in subtree of v

struct DsuOnTree {
    int n;
    const vector<vector<int>>& adj;
    vector<int> sz, heavy, color, ans;
    vector<int> freq;          // freq[c] = how many times color c appears in current set
    int cur_distinct = 0;      // current number of distinct colors in the set

    DsuOnTree(const vector<vector<int>>& adj, vector<int>& color)
        : n(adj.size()), adj(adj), sz(n), heavy(n, -1),
          color(color), ans(n, 0), freq(*max_element(color.begin(), color.end()) + 1, 0) {}

    void dfs_sz(int v, int p) {
        sz[v] = 1;
        int max_sz = 0;
        for (int u : adj[v]) {
            if (u == p) continue;
            dfs_sz(u, v);
            sz[v] += sz[u];
            if (sz[u] > max_sz) {
                max_sz = sz[u];
                heavy[v] = u;
            }
        }
    }

    void add(int v, int p) {
        if (++freq[color[v]] == 1) ++cur_distinct;
        for (int u : adj[v]) {
            if (u == p) continue;
            add(u, v);
        }
    }

    void remove(int v, int p) {
        if (--freq[color[v]] == 0) --cur_distinct;
        for (int u : adj[v]) {
            if (u == p) continue;
            remove(u, v);
        }
    }

    // keep_heavy: if true, do not clear the heavy child's contribution after processing
    void dfs(int v, int p, bool keep) {
        // Process light children first, clearing after each
        for (int u : adj[v]) {
            if (u == p || u == heavy[v]) continue;
            dfs(u, v, false);
        }
        // Process heavy child and keep its data
        if (heavy[v] != -1) dfs(heavy[v], v, true);

        // Add all light children and v itself into the current set
        for (int u : adj[v]) {
            if (u == p || u == heavy[v]) continue;
            add(u, v);
        }
        if (++freq[color[v]] == 1) ++cur_distinct;

        ans[v] = cur_distinct;

        if (!keep) remove(v, p);
    }

    // Returns ans[v] = number of distinct colors in subtree of v, for all v
    vector<int> solve() {
        dfs_sz(0, -1);
        dfs(0, -1, false);
        return ans;
    }
};
