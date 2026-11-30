// Link-Cut Tree (Dynamic Trees)
// 0-indexed external vertices [0..n-1]; internal index 0 is null sentinel.
// Supports: link, cut, connected, find_root, make_root, point update, path sum query.

struct LinkCutTree {
    int n;
    vector<int> p, rev;
    vector<array<int, 2>> c;
    vector<long long> val, sum;

    LinkCutTree(int n = 0) : n(n), p(n + 1, 0), rev(n + 1, 0),
        c(n + 1, {0, 0}), val(n + 1, 0), sum(n + 1, 0) {}

    LinkCutTree(const vector<long long>& a) : LinkCutTree((int)a.size()) {
        for (int i = 0; i < n; i++) val[i + 1] = sum[i + 1] = a[i];
    }

    bool is_root(int x) const {
        return !p[x] || (c[p[x]][0] != x && c[p[x]][1] != x);
    }

    void flip(int x) {
        if (!x) return;
        rev[x] ^= 1;
        swap(c[x][0], c[x][1]);
    }

    void push(int x) {
        if (rev[x]) {
            flip(c[x][0]);
            flip(c[x][1]);
            rev[x] = 0;
        }
    }

    void pull(int x) {
        sum[x] = sum[c[x][0]] + val[x] + sum[c[x][1]]; // customize
    }

    void push_all(int x) {
        if (!is_root(x)) push_all(p[x]);
        push(x);
    }

    void rotate(int x) {
        int y = p[x], z = p[y], d = (c[y][1] == x);
        if (!is_root(y)) c[z][c[z][1] == y] = x;
        p[x] = z;
        c[y][d] = c[x][d ^ 1];
        if (c[y][d]) p[c[y][d]] = y;
        c[x][d ^ 1] = y;
        p[y] = x;
        pull(y);
        pull(x);
    }

    void splay(int x) {
        push_all(x);
        while (!is_root(x)) {
            int y = p[x], z = p[y];
            if (!is_root(y))
                rotate(((c[y][1] == x) == (c[z][1] == y)) ? y : x);
            rotate(x);
        }
    }

    int access(int x) {
        int last = 0;
        for (int y = x; y; y = p[y]) {
            splay(y);
            c[y][1] = last;
            pull(y);
            last = y;
        }
        splay(x);
        return last;
    }

    void make_root(int u) {
        access(u + 1);
        flip(u + 1);
    }

    int find_root(int u) {
        int x = u + 1;
        access(x);
        while (c[x][0]) {
            push(x);
            x = c[x][0];
        }
        splay(x);
        return x - 1;
    }

    bool connected(int u, int v) {
        if (u == v) return true;
        make_root(u);
        return find_root(v) == u;
    }

    bool link(int u, int v) {
        if (u == v) return false;
        make_root(u);
        if (find_root(v) == u) return false;
        p[u + 1] = v + 1;
        return true;
    }

    bool cut(int u, int v) {
        if (u == v) return false;
        make_root(u);
        access(v + 1);
        if (c[v + 1][0] != u + 1) return false;
        push(u + 1);
        if (c[u + 1][1] != 0) return false;
        c[v + 1][0] = p[u + 1] = 0;
        pull(v + 1);
        return true;
    }

    void set_val(int u, long long v) {
        access(u + 1);
        val[u + 1] = v;
        pull(u + 1);
    }

    void add_val(int u, long long delta) {
        access(u + 1);
        val[u + 1] += delta;
        pull(u + 1);
    }

    long long path_sum(int u, int v) {
        make_root(u);
        access(v + 1);
        return sum[v + 1];
    }
};
