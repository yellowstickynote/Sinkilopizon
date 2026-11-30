struct WaveletTree {
    int lo, hi;
    WaveletTree *left = nullptr, *right = nullptr;
    vector<int> cnt_left; // cnt_left[i] = # of elements in first i that went left

    WaveletTree(vector<int>::iterator from, vector<int>::iterator to, int lo, int hi)
        : lo(lo), hi(hi) {
        if (from >= to || lo == hi) return;
        int mid = lo + (hi - lo) / 2;
        cnt_left.reserve(to - from + 1);
        cnt_left.push_back(0);
        for (auto it = from; it != to; ++it) {
            cnt_left.push_back(cnt_left.back() + (*it <= mid ? 1 : 0));
        }
        auto pivot = stable_partition(from, to, [mid](int x) { return x <= mid; });
        left  = new WaveletTree(from,   pivot, lo,      mid);
        right = new WaveletTree(pivot,  to,    mid + 1, hi);
    }

    // Build from vector; values must be in [lo, hi]
    WaveletTree(vector<int> arr, int lo, int hi)
        : WaveletTree(arr.begin(), arr.end(), lo, hi) {}

    ~WaveletTree() { delete left; delete right; }

    // k-th smallest in arr[l..r], 1-indexed k, 0-indexed l/r
    int kth(int l, int r, int k) {
        if (lo == hi) return lo;
        int lb = cnt_left[l];         // elements < l that went left
        int rb = cnt_left[r + 1];     // elements <= r that went left
        int in_left = rb - lb;
        if (k <= in_left)
            return left->kth(lb, rb - 1, k);
        else
            return right->kth(l - lb, r - rb, k - in_left);
    }

    // Count of elements < x in arr[l..r], 0-indexed l/r
    int count_less(int l, int r, int x) {
        if (lo == hi || x <= lo) return 0;
        if (x > hi) return r - l + 1;
        int mid = lo + (hi - lo) / 2;
        int lb = cnt_left[l];
        int rb = cnt_left[r + 1];
        if (x <= mid + 1)
            return left->count_less(lb, rb - 1, x);
        else
            return (rb - lb) + right->count_less(l - lb, r - rb, x);
    }

    // Count of elements in [x, y] in arr[l..r], 0-indexed l/r
    int count_range(int l, int r, int x, int y) {
        return count_less(l, r, y + 1) - count_less(l, r, x);
    }
};
