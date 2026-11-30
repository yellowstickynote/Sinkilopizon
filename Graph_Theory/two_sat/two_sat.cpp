// 2-SAT using Kosaraju's SCC.
// Variables: 0..n-1. Node for x = 2*x, node for ¬x = 2*x+1.
struct TwoSat {
    int n;
    vector<vector<int>> adj, radj;
    vector<int> order, comp;
    vector<bool> visited;
    vector<bool> assignment;

    TwoSat(int n) : n(n), adj(2*n), radj(2*n), comp(2*n), visited(2*n), assignment(n) {}

    // Adds the implication u_neg ? ¬u : u  =>  v_neg ? ¬v : v
    void implies(int u, bool neg_u, int v, bool neg_v) {
        adj[2*u + neg_u].push_back(2*v + neg_v);
        radj[2*v + neg_v].push_back(2*u + neg_u);
    }

    // Adds the clause (u_val) OR (v_val), where neg_x=true means ¬x
    void add_clause(int u, bool neg_u, int v, bool neg_v) {
        // ¬A => B  and  ¬B => A
        implies(u, !neg_u, v, neg_v);
        implies(v, !neg_v, u, neg_u);
    }

    // Force variable x to value val
    void set_val(int x, bool val) {
        add_clause(x, !val, x, !val);
    }

    void dfs1(int v) {
        visited[v] = true;
        for (int u : adj[v]) if (!visited[u]) dfs1(u);
        order.push_back(v);
    }

    void dfs2(int v, int c) {
        comp[v] = c;
        for (int u : radj[v]) if (comp[u] == -1) dfs2(u, c);
    }

    // Returns false if unsatisfiable. Fills assignment[i] on success.
    bool solve() {
        fill(visited.begin(), visited.end(), false);
        order.clear();
        for (int i = 0; i < 2*n; i++) if (!visited[i]) dfs1(i);
        fill(comp.begin(), comp.end(), -1);
        int c = 0;
        for (int i = 2*n - 1; i >= 0; i--)
            if (comp[order[i]] == -1) dfs2(order[i], c++);
        for (int i = 0; i < n; i++) {
            if (comp[2*i] == comp[2*i+1]) return false;
            assignment[i] = comp[2*i] > comp[2*i+1];
        }
        return true;
    }
};
