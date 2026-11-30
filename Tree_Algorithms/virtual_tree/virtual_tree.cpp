// Virtual Tree (Auxiliary Tree)
// Given a set of K key nodes, builds the minimal subtree connecting them.
// Prerequisites: Euler tour (tin/tout) + binary-lifting LCA.
// build(nodes) returns the adjacency list of the virtual tree and the
// sorted list of nodes it contains (key nodes + their pairwise LCAs).

struct VirtualTree {
    int n, LOG;
    const vector<vector<int>>& adj;
    vector<int>              tin, tout, depth;
    vector<vector<int>>      up;   // binary lifting table

    VirtualTree(const vector<vector<int>>& adj, int root = 0)
        : n(adj.size()), LOG(1), adj(adj),
          tin(n), tout(n), depth(n, 0) {
        while ((1 << LOG) < n) ++LOG;
        up.assign(LOG, vector<int>(n, root));
        int timer = 0;
        // iterative DFS to avoid stack overflow on large trees
        dfs(root, -1, timer);
    }

    void dfs(int root, int par, int& timer) {
        struct Frame { int v, p, ci; };  // ci = child index
        vector<Frame> call_stack;
        call_stack.push_back({root, par, 0});
        up[0][root] = (par == -1) ? root : par;
        tin[root] = timer++;
        while (!call_stack.empty()) {
            auto& [v, p, ci] = call_stack.back();
            if (ci < (int)adj[v].size()) {
                int u = adj[v][ci++];
                if (u == p) continue;
                depth[u] = depth[v] + 1;
                up[0][u] = v;
                for (int k = 1; k < LOG; ++k)
                    up[k][u] = up[k-1][up[k-1][u]];
                tin[u] = timer++;
                call_stack.push_back({u, v, 0});
            } else {
                tout[v] = timer++;
                call_stack.pop_back();
            }
        }
        // fill up table for root
        for (int k = 1; k < LOG; ++k)
            up[k][root] = up[k-1][up[k-1][root]];
    }

    bool is_ancestor(int u, int v) const {
        return tin[u] <= tin[v] && tout[v] <= tout[u];
    }

    int lca(int u, int v) const {
        if (is_ancestor(u, v)) return u;
        if (is_ancestor(v, u)) return v;
        for (int k = LOG - 1; k >= 0; --k)
            if (!is_ancestor(up[k][u], v)) u = up[k][u];
        return up[0][u];
    }

    // Comparator: DFS entry order
    bool dfs_before(int u, int v) const { return tin[u] < tin[v]; }

    // Returns {virtual_adj, nodes_in_virtual_tree}
    // virtual_adj is indexed by original node IDs (sparse — only used nodes have entries)
    pair<vector<vector<int>>, vector<int>>
    build(vector<int> nodes) {
        // Sort by DFS entry time, deduplicate
        sort(nodes.begin(), nodes.end(), [&](int a, int b){ return tin[a] < tin[b]; });
        nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());

        // Add pairwise LCAs of consecutive nodes in DFS order
        int m = nodes.size();
        for (int i = 0; i + 1 < m; ++i)
            nodes.push_back(lca(nodes[i], nodes[i+1]));

        // Deduplicate and sort again
        sort(nodes.begin(), nodes.end(), [&](int a, int b){ return tin[a] < tin[b]; });
        nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());

        // Build virtual tree edges via stack
        vector<vector<int>> vadj(n);
        vector<int> stk;
        for (int v : nodes) {
            if (stk.empty()) {
                stk.push_back(v);
            } else {
                int l = lca(v, stk.back());
                if (l != stk.back()) {
                    while (stk.size() >= 2 && depth[stk[stk.size()-2]] >= depth[l]) {
                        vadj[stk[stk.size()-2]].push_back(stk.back());
                        vadj[stk.back()].push_back(stk[stk.size()-2]);
                        stk.pop_back();
                    }
                    if (stk.back() != l) {
                        vadj[l].push_back(stk.back());
                        vadj[stk.back()].push_back(l);
                        stk.pop_back();
                        stk.push_back(l);
                    }
                }
                stk.push_back(v);
            }
        }
        while (stk.size() >= 2) {
            vadj[stk[stk.size()-2]].push_back(stk.back());
            vadj[stk.back()].push_back(stk[stk.size()-2]);
            stk.pop_back();
        }

        return {vadj, nodes};
    }
};
