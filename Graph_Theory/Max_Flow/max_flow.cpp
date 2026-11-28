template <class T = long long>
struct Dinic {
    struct Edge { int to, rev; T cap; };
    vector<vector<Edge>> g;
    vector<int> lvl, ptr;

    Dinic(int n) : g(n), lvl(n), ptr(n) {}

    void add_edge(int u, int v, T cap, T rcap = 0) {
        g[u].push_back({v, (int)g[v].size() + (u == v), cap});
        g[v].push_back({u, (int)g[u].size() - 1, rcap});
    }

    bool bfs(int s, int t) {
        fill(lvl.begin(), lvl.end(), -1);
        queue<int> q;
        lvl[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto& e : g[u])
                if (e.cap > 0 && lvl[e.to] < 0)
                    lvl[e.to] = lvl[u] + 1, q.push(e.to);
        }
        return lvl[t] >= 0;
    }

    T dfs(int u, int t, T f) {
        if (u == t || !f) return f;
        for (int& i = ptr[u]; i < (int)g[u].size(); ++i) {
            auto& e = g[u][i];
            if (e.cap > 0 && lvl[e.to] == lvl[u] + 1) {
                if (T p = dfs(e.to, t, min(f, e.cap))) {
                    e.cap -= p;
                    g[e.to][e.rev].cap += p;
                    return p;
                }
            }
        }
        return 0;
    }

    T max_flow(int s, int t) {
        if (s == t) return 0;
        T flow = 0, inf = numeric_limits<T>::max();
        while (bfs(s, t)) {
            fill(ptr.begin(), ptr.end(), 0);
            while (T p = dfs(s, t, inf)) flow += p;
        }
        return flow;
    }

    // Call after max_flow(s, t): true iff u is on the S-side of the min-cut
    bool in_min_cut(int u) const { return lvl[u] >= 0>= 0; }
};
