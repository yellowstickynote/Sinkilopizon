struct DSURollback {
    int comps;
    vector<int> parent, sz;
    vector<pair<int, int>> hist;

    DSURollback(int n = 0) { init(n); }

    void init(int n) {
        comps = n;
        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);
        hist.clear();
    }

    int find(int x) const {
        while (parent[x] != x) x = parent[x];
        return x;
    }

    bool same(int a, int b) const { return find(a) == find(b); }

    int size(int x) const { return sz[find(x)]; }

    int snapshot() const { return (int)hist.size(); }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            hist.push_back({-1, -1});
            return false;
        }
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        comps--;
        hist.push_back({a, b});
        return true;
    }

    void undo() {
        if (hist.empty()) return;
        auto [a, b] = hist.back();
        hist.pop_back();
        if (a == -1) return;
        parent[b] = b;
        sz[a] -= sz[b];
        comps++;
    }

    void rollback(int snap) {
        while ((int)hist.size() > snap) undo();
    }
};
