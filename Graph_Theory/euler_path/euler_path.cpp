// Euler Path / Circuit using Hierholzer's algorithm.
// Supports directed and undirected graphs.
struct EulerPath {
    int n;
    bool directed;
    vector<vector<pair<int,int>>> adj; // {neighbor, edge_id}
    vector<int> deg_in, deg_out;       // for directed
    vector<int> deg;                   // for undirected
    vector<bool> used_edge;
    int edge_cnt;

    EulerPath(int n, bool directed = false)
        : n(n), directed(directed), adj(n),
          deg_in(n, 0), deg_out(n, 0), deg(n, 0), edge_cnt(0) {}

    void add_edge(int u, int v) {
        int id = edge_cnt++;
        adj[u].push_back({v, id});
        if (!directed) {
            adj[v].push_back({u, id});
            deg[u]++; deg[v]++;
        } else {
            deg_out[u]++; deg_in[v]++;
        }
        used_edge.push_back(false);
    }

    // Returns Euler path/circuit starting from `start`, or empty if impossible.
    vector<int> find(int start) {
        // Check conditions
        if (!directed) {
            int odd = 0, s = -1;
            for (int i = 0; i < n; i++) if (deg[i] % 2 == 1) { odd++; s = i; }
            if (odd != 0 && odd != 2) return {};
            if (odd == 2) start = s; // path: start from an odd-degree node
        } else {
            int diff_plus = 0, diff_minus = 0, s = -1;
            for (int i = 0; i < n; i++) {
                int d = deg_out[i] - deg_in[i];
                if (d == 1) { diff_plus++; s = i; }
                else if (d == -1) diff_minus++;
                else if (d != 0) return {};
            }
            if (diff_plus == 0 && diff_minus == 0) { /* circuit, start ok */ }
            else if (diff_plus == 1 && diff_minus == 1) start = s;
            else return {};
        }

        // Hierholzer
        vector<int> iter(n, 0);
        vector<int> path;
        stack<int> stk;
        stk.push(start);
        while (!stk.empty()) {
            int u = stk.top();
            bool found = false;
            while (iter[u] < (int)adj[u].size()) {
                auto [v, id] = adj[u][iter[u]++];
                if (!used_edge[id]) {
                    used_edge[id] = true;
                    stk.push(v);
                    found = true;
                    break;
                }
            }
            if (!found) {
                path.push_back(u);
                stk.pop();
            }
        }

        // Verify all edges used
        if ((int)path.size() != edge_cnt + 1) return {};
        reverse(path.begin(), path.end());
        return path;
    }
};
