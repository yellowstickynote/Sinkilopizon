// SOS DP: Sum over Subsets / Supersets
// After sos(f, n):        f[m] = sum of original f[s] for all s ⊆ m
// After sos_super(f, n):  f[m] = sum of original f[s] for all s ⊇ m
// In-place. O(n * 2^n) time and O(2^n) space.

template<class T>
void sos(vector<T>& f, int n) {
    // For each bit, propagate contributions from subsets with that bit unset.
    for (int i = 0; i < n; ++i)
        for (int mask = 0; mask < (1 << n); ++mask)
            if (mask >> i & 1)
                f[mask] += f[mask ^ (1 << i)];
}

// Superset sum: f[m] = sum of original f[s] for all s ⊇ m
template<class T>
void sos_super(vector<T>& f, int n) {
    for (int i = 0; i < n; ++i)
        for (int mask = 0; mask < (1 << n); ++mask)
            if (!((mask >> i) & 1))
                f[mask] += f[mask | (1 << i)];
}

// OR convolution: h[m] = sum_{a|b == m} f[a]*g[b]
// Equivalent to: zeta-transform f and g (sos), multiply pointwise, Mobius invert.
template<class T>
vector<T> or_conv(vector<T> f, vector<T> g, int n) {
    sos(f, n);
    sos(g, n);
    for (int m = 0; m < (1 << n); ++m) f[m] *= g[m];
    // Mobius inversion (subset-sum Mobius)
    for (int i = 0; i < n; ++i)
        for (int mask = 0; mask < (1 << n); ++mask)
            if (mask >> i & 1)
                f[mask] -= f[mask ^ (1 << i)];
    return f;
}

// AND convolution: h[m] = sum_{a&b == m} f[a]*g[b]
template<class T>
vector<T> and_conv(vector<T> f, vector<T> g, int n) {
    sos_super(f, n);
    sos_super(g, n);
    for (int m = 0; m < (1 << n); ++m) f[m] *= g[m];
    // Mobius inversion for superset
    for (int i = 0; i < n; ++i)
        for (int mask = 0; mask < (1 << n); ++mask)
            if (!((mask >> i) & 1))
                f[mask] -= f[mask | (1 << i)];
    return f;
}
