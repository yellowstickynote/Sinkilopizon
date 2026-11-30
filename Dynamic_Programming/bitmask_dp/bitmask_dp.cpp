// Bitmask DP patterns (N <= 20)
// dist[u][v]: edge weight from u to v (use >= INF for missing edges)

long long hamiltonian_min_path(const vector<vector<long long>>& dist) {
    const long long INF = 4e18;
    int n = (int)dist.size();
    if (n == 0) return 0;
    int full = (1 << n) - 1;
    vector<vector<long long>> dp(1 << n, vector<long long>(n, INF));
    for (int i = 0; i < n; i++) dp[1 << i][i] = 0;

    for (int mask = 1; mask <= full; mask++) {
        for (int u = 0; u < n; u++) {
            if (!((mask >> u) & 1) || dp[mask][u] >= INF) continue;
            for (int v = 0; v < n; v++) {
                if ((mask >> v) & 1 || dist[u][v] >= INF) continue;
                int nmask = mask | (1 << v);
                dp[nmask][v] = min(dp[nmask][v], dp[mask][u] + dist[u][v]);
            }
        }
    }
    return *min_element(dp[full].begin(), dp[full].end());
}

long long tsp(const vector<vector<long long>>& dist, int start = 0) {
    const long long INF = 4e18;
    int n = (int)dist.size();
    if (n <= 1) return 0;
    int full = (1 << n) - 1;
    vector<vector<long long>> dp(1 << n, vector<long long>(n, INF));
    dp[1 << start][start] = 0;

    for (int mask = 1; mask <= full; mask++) {
        if (!((mask >> start) & 1)) continue;
        for (int u = 0; u < n; u++) {
            if (!((mask >> u) & 1) || dp[mask][u] >= INF) continue;
            for (int v = 0; v < n; v++) {
                if ((mask >> v) & 1 || dist[u][v] >= INF) continue;
                int nmask = mask | (1 << v);
                dp[nmask][v] = min(dp[nmask][v], dp[mask][u] + dist[u][v]);
            }
        }
    }
    long long ans = INF;
    for (int u = 0; u < n; u++) {
        if (u != start && dp[full][u] < INF && dist[u][start] < INF)
            ans = min(ans, dp[full][u] + dist[u][start]);
    }
    return ans;
}

// Minimum cost to partition {0..n-1} into subsets where subset m costs group_cost[m]
// Complexity: O(3^n) via submask enumeration
long long min_subset_partition(int n, const vector<long long>& group_cost) {
    const long long INF = 4e18;
    int full = (1 << n) - 1;
    vector<long long> dp(1 << n, INF);
    dp[0] = 0;
    for (int mask = 1; mask <= full; mask++) {
        for (int sub = mask; sub; sub = (sub - 1) & mask) {
            if (dp[mask ^ sub] < INF && group_cost[sub] < INF)
                dp[mask] = min(dp[mask], dp[mask ^ sub] + group_cost[sub]);
        }
    }
    return dp[full];
}
