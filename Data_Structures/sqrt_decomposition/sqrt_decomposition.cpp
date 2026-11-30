struct SqrtDecomp {
    int n, B;                     // B = block size = ceil(sqrt(n))
    vector<long long> arr;
    vector<long long> block_sum;  // sum of elements in each block
    vector<long long> lazy;       // pending add for entire block

    SqrtDecomp(const vector<long long>& a) : n(a.size()), arr(a) {
        B = max<long long>(1, sqrt(n));
        int nb = (n + B - 1) / B;
        block_sum.assign(nb, 0LL);
        lazy.assign(nb, 0LL);
        for (int i = 0; i < n; ++i)
            block_sum[i / B] += arr[i];
    }

    // Point update: arr[pos] += val
    void update(int pos, long long val) {
        arr[pos] += val;
        block_sum[pos / B] += val;
    }

    // Range add: arr[l..r] += val, O(sqrt(n))
    void range_update(int l, int r, long long val) {
        int bl = l / B, br = r / B;
        if (bl == br) {
            for (int i = l; i <= r; ++i) arr[i] += val;
            block_sum[bl] += val * (r - l + 1);
            return;
        }
        // Partial left block
        for (int i = l; i < (bl + 1) * B; ++i) arr[i] += val;
        block_sum[bl] += val * ((bl + 1) * B - l);
        // Full middle blocks
        for (int b = bl + 1; b < br; ++b) {
            lazy[b] += val;
            block_sum[b] += val * B;
        }
        // Partial right block
        for (int i = br * B; i <= r; ++i) arr[i] += val;
        block_sum[br] += val * (r - br * B + 1);
    }

    // Point query (accounts for lazy)
    long long point_query(int pos) {
        return arr[pos] + lazy[pos / B];
    }

    // Range sum query: sum of arr[l..r], O(sqrt(n))
    // Works with both point updates and range updates (via lazy)
    long long range_query(int l, int r) {
        int bl = l / B, br = r / B;
        long long res = 0;
        if (bl == br) {
            for (int i = l; i <= r; ++i) res += arr[i];
            res += lazy[bl] * (r - l + 1);
            return res;
        }
        // Partial left block
        for (int i = l; i < (bl + 1) * B; ++i) res += arr[i];
        res += lazy[bl] * ((bl + 1) * B - l);
        // Full middle blocks (use precomputed sums)
        for (int b = bl + 1; b < br; ++b) res += block_sum[b];
        // Partial right block
        for (int i = br * B; i <= r; ++i) res += arr[i];
        res += lazy[br] * (r - br * B + 1);
        return res;
    }

    // Simple range sum (no lazy, use after point updates only)
    long long query(int l, int r) {
        int bl = l / B, br = r / B;
        long long res = 0;
        if (bl == br) {
            for (int i = l; i <= r; ++i) res += arr[i];
            return res;
        }
        for (int i = l; i < (bl + 1) * B; ++i) res += arr[i];
        for (int b = bl + 1; b < br; ++b)       res += block_sum[b];
        for (int i = br * B; i <= r; ++i)        res += arr[i];
        return res;
    }
};
