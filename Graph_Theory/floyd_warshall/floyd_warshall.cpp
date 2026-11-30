struct FloydWarshall {
    int n;
    vector<vector<long long>> dist;
    static constexpr long long INF = 1e18;

    FloydWarshall(int n) : n(n), dist(n, vector<long long>(n, INF)) {
        for (int i = 0; i < n; i++) dist[i][i] = 0;
    }

    void add_edge(int u, int v, long long w) {
        dist[u][v] = min(dist[u][v], w);
    }

    // O(n^3). After run(), dist[i][i] < 0 means node i is on a negative cycle.
    void run() {
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (dist[i][k] != INF && dist[k][j] != INF)
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
    }

    // Returns true if there is a negative cycle reachable between u and v
    bool has_neg_cycle(int u, int v) {
        for (int k = 0; k < n; k++)
            if (dist[k][k] < 0 && dist[u][k] != INF && dist[k][v] != INF)
                return true;
        return false;
    }
};
