// Min-Cost Max-Flow using SPFA (Bellman-Ford queue) for shortest path.
// Supports negative-cost edges. Nodes: 0..n-1.
struct MCMF {
    struct Edge {
        int to, rev;
        long long cap, cost;
    };

    int n;
    vector<vector<Edge>> graph;
    static constexpr long long INF = 1e18;

    MCMF(int n) : n(n), graph(n) {}

    void add_edge(int u, int v, long long cap, long long cost) {
        graph[u].push_back({v, (int)graph[v].size(),     cap,  cost});
        graph[v].push_back({u, (int)graph[u].size() - 1,   0, -cost});
    }

    // Returns {max_flow, min_cost}
    pair<long long, long long> run(int s, int t) {
        long long flow = 0, cost = 0;
        while (true) {
            // SPFA
            vector<long long> dist(n, INF);
            vector<bool> in_queue(n, false);
            vector<int> prev_v(n, -1), prev_e(n, -1);
            dist[s] = 0;
            queue<int> q;
            q.push(s); in_queue[s] = true;
            while (!q.empty()) {
                int u = q.front(); q.pop();
                in_queue[u] = false;
                for (int i = 0; i < (int)graph[u].size(); i++) {
                    auto& e = graph[u][i];
                    if (e.cap > 0 && dist[u] + e.cost < dist[e.to]) {
                        dist[e.to] = dist[u] + e.cost;
                        prev_v[e.to] = u;
                        prev_e[e.to] = i;
                        if (!in_queue[e.to]) {
                            in_queue[e.to] = true;
                            q.push(e.to);
                        }
                    }
                }
            }
            if (dist[t] == INF) break;

            // Find max flow along shortest path
            long long d = INF;
            for (int v = t; v != s; v = prev_v[v])
                d = min(d, graph[prev_v[v]][prev_e[v]].cap);

            // Augment
            for (int v = t; v != s; v = prev_v[v]) {
                auto& e = graph[prev_v[v]][prev_e[v]];
                e.cap -= d;
                graph[v][e.rev].cap += d;
            }
            flow += d;
            cost += d * dist[t];
        }
        return {flow, cost};
    }
};
