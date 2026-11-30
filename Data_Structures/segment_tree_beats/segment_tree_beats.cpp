struct SegTreeBeats {
    struct Node {
        long long sum;
        long long max1;      // maximum value
        long long max2;      // strict second maximum
        int       max_cnt;   // count of elements equal to max1
        long long min1;      // minimum value
        long long lazy_add;  // pending add for all elements
        long long lazy_chmin;// pending chmin (applied after add)
    };

    int n;
    vector<Node> tree;

    static constexpr long long NEG_INF = LLONG_MIN / 2;
    static constexpr long long POS_INF = LLONG_MAX / 2;

    void build(vector<long long>& a, int v, int tl, int tr) {
        tree[v].lazy_add = 0;
        tree[v].lazy_chmin = POS_INF;
        if (tl == tr) {
            tree[v].sum = tree[v].max1 = tree[v].min1 = a[tl];
            tree[v].max2 = NEG_INF;
            tree[v].max_cnt = 1;
            return;
        }
        int tm = (tl + tr) / 2;
        build(a, 2*v, tl, tm);
        build(a, 2*v+1, tm+1, tr);
        pull(v);
    }

    void pull(int v) {
        auto& L = tree[2*v]; auto& R = tree[2*v+1]; auto& V = tree[v];
        V.sum = L.sum + R.sum;
        V.min1 = min(L.min1, R.min1);
        if (L.max1 == R.max1) {
            V.max1    = L.max1;
            V.max2    = max(L.max2, R.max2);
            V.max_cnt = L.max_cnt + R.max_cnt;
        } else if (L.max1 > R.max1) {
            V.max1    = L.max1;
            V.max2    = max(L.max2, R.max1);
            V.max_cnt = L.max_cnt;
        } else {
            V.max1    = R.max1;
            V.max2    = max(L.max1, R.max2);
            V.max_cnt = R.max_cnt;
        }
    }

    // Apply add then chmin to a node (only valid if chmin > node.max2)
    void push_add(int v, int len, long long add) {
        tree[v].sum     += add * len;
        tree[v].max1    += add;
        if (tree[v].max2 != NEG_INF) tree[v].max2 += add;
        tree[v].min1    += add;
        tree[v].lazy_add += add;
        if (tree[v].lazy_chmin != POS_INF) tree[v].lazy_chmin += add;
    }

    void push_chmin(int v, long long val) {
        if (val >= tree[v].max1) return;
        tree[v].sum    -= (long long)tree[v].max_cnt * (tree[v].max1 - val);
        tree[v].max1    = val;
        tree[v].lazy_chmin = min(tree[v].lazy_chmin, val);
    }

    void push_down(int v, int tl, int tr) {
        int tm = (tl + tr) / 2;
        if (tree[v].lazy_add != 0) {
            push_add(2*v,   tm - tl + 1,     tree[v].lazy_add);
            push_add(2*v+1, tr - tm,          tree[v].lazy_add);
            tree[v].lazy_add = 0;
        }
        if (tree[v].lazy_chmin != POS_INF) {
            push_chmin(2*v,   tree[v].lazy_chmin);
            push_chmin(2*v+1, tree[v].lazy_chmin);
            tree[v].lazy_chmin = POS_INF;
        }
    }

    void _update_chmin(int v, int tl, int tr, int l, int r, long long val) {
        if (l > tr || r < tl || tree[v].max1 <= val) return;
        if (l <= tl && tr <= r && tree[v].max2 < val) {
            push_chmin(v, val); return;
        }
        push_down(v, tl, tr);
        int tm = (tl + tr) / 2;
        _update_chmin(2*v, tl, tm, l, r, val);
        _update_chmin(2*v+1, tm+1, tr, l, r, val);
        pull(v);
    }

    void _update_add(int v, int tl, int tr, int l, int r, long long val) {
        if (l > tr || r < tl) return;
        if (l <= tl && tr <= r) { push_add(v, tr - tl + 1, val); return; }
        push_down(v, tl, tr);
        int tm = (tl + tr) / 2;
        _update_add(2*v, tl, tm, l, r, val);
        _update_add(2*v+1, tm+1, tr, l, r, val);
        pull(v);
    }

    long long _query_sum(int v, int tl, int tr, int l, int r) {
        if (l > tr || r < tl) return 0;
        if (l <= tl && tr <= r) return tree[v].sum;
        push_down(v, tl, tr);
        int tm = (tl + tr) / 2;
        return _query_sum(2*v, tl, tm, l, r) + _query_sum(2*v+1, tm+1, tr, l, r);
    }

    long long _query_max(int v, int tl, int tr, int l, int r) {
        if (l > tr || r < tl) return NEG_INF;
        if (l <= tl && tr <= r) return tree[v].max1;
        push_down(v, tl, tr);
        int tm = (tl + tr) / 2;
        return max(_query_max(2*v, tl, tm, l, r), _query_max(2*v+1, tm+1, tr, l, r));
    }

    SegTreeBeats() = default;
    SegTreeBeats(vector<long long> arr) : n(arr.size()), tree(4 * arr.size()) {
        build(arr, 1, 0, n - 1);
    }

    // Set a[i] = min(a[i], v) for i in [l, r] (0-indexed), amortized O(log^2 n)
    void update_chmin(int l, int r, long long v) { _update_chmin(1, 0, n-1, l, r, v); }

    // Add v to all elements in [l, r] (0-indexed), O(log n)
    void update_add(int l, int r, long long v)   { _update_add(1, 0, n-1, l, r, v); }

    // Sum of a[l..r] (0-indexed)
    long long query_sum(int l, int r)            { return _query_sum(1, 0, n-1, l, r); }

    // Maximum of a[l..r] (0-indexed)
    long long query_max(int l, int r)            { return _query_max(1, 0, n-1, l, r); }
};
