struct BellmanFord {
    int n;
    struct Edge { int u, v; long long w; };
    vector<Edge> edges;
    vector<long long> dist;
    vector<int> par;
    bool neg_cycle;
    static constexpr long long INF = 1e18;

    BellmanFord(int n) : n(n), dist(n, INF), par(n, -1), neg_cycle(false) {}

    void add_edge(int u, int v, long long w) {
        edges.push_back({u, v, w});
    }

    // Returns false if a negative cycle is reachable from s
    bool run(int s) {
        fill(dist.begin(), dist.end(), INF);
        fill(par.begin(), par.end(), -1);
        dist[s] = 0;
        int last_updated = -1;
        for (int iter = 0; iter < n; iter++) {
            last_updated = -1;
            for (auto& [u, v, w] : edges) {
                if (dist[u] != INF && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    par[v] = u;
                    last_updated = v;
                }
            }
        }
        neg_cycle = (last_updated != -1);
        return !neg_cycle;
    }

    bool has_neg_cycle() const { return neg_cycle; }

    // Reconstruct path from s to t (valid only if no negative cycle)
    vector<int> path(int t) {
        if (dist[t] == INF) return {};
        vector<int> p;
        for (int v = t; v != -1; v = par[v]) {
            p.push_back(v);
            if ((int)p.size() > n) return {}; // cycle guard
        }
        reverse(p.begin(), p.end());
        return p;
    }
};
