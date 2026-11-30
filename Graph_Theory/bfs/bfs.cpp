struct BFS {
    int n;
    vector<vector<pair<int,int>>> adj; // {neighbor, weight (0 or 1)}
    vector<int> dist, par;
    static constexpr int INF = 1e9;

    BFS(int n) : n(n), adj(n), dist(n, INF), par(n, -1) {}

    void add_edge(int u, int v, int w = 1, bool directed = false) {
        adj[u].push_back({v, w});
        if (!directed) adj[v].push_back({u, w});
    }

    void run(int s) {
        fill(dist.begin(), dist.end(), INF);
        fill(par.begin(), par.end(), -1);
        dist[s] = 0;
        deque<int> dq;
        dq.push_back(s);
        while (!dq.empty()) {
            int u = dq.front(); dq.pop_front();
            for (auto [v, w] : adj[u]) {
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    par[v] = u;
                    if (w == 0) dq.push_front(v);
                    else        dq.push_back(v);
                }
            }
        }
    }

    // Reconstruct path from s to t (must call run(s) first)
    vector<int> path(int t) {
        if (dist[t] == INF) return {};
        vector<int> p;
        for (int v = t; v != -1; v = par[v]) p.push_back(v);
        reverse(p.begin(), p.end());
        return p;
    }
};
