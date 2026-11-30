// Harmonic Sum / Floor Sum
// harmonic_sum(N): sum of floor(N/i) for i in [1, N], O(sqrt(N))
// harmonic_sum(N, l, r): sum of floor(N/i) for i in [l, r]
// floor_sum(n, m, a, b): sum of floor((a*i + b) / m) for i in [0, n-1]

// Sum of floor(N/i) for i in [1, N]
// Uses block trick: for each distinct value v = floor(N/i),
// all i in [N/(v+1)+1, N/v] give the same quotient
long long harmonic_sum(long long N) {
    long long res = 0;
    for (long long lo = 1, hi; lo <= N; lo = hi + 1) {
        long long q = N / lo;
        hi = N / q; // last i with floor(N/i) = q
        res += q * (hi - lo + 1);
    }
    return res;
}

// Sum of floor(N/i) for i in [l, r]
long long harmonic_sum(long long N, long long l, long long r) {
    if (l > r || l > N) return 0;
    r = min(r, N);
    long long res = 0;
    for (long long lo = l, hi; lo <= r; lo = hi + 1) {
        long long q = N / lo;
        hi = min(r, N / q);
        res += q * (hi - lo + 1);
    }
    return res;
}

// floor_sum: sum_{i=0}^{n-1} floor((a*i + b) / m)
// Equivalent to AtCoder Library's floor_sum; works for non-negative a, b, m, n
long long floor_sum(long long n, long long m, long long a, long long b) {
    long long res = 0;
    while (true) {
        if (a >= m) {
            res += (long long)((__int128)n * (n - 1) / 2 * (a / m));
            a %= m;
        }
        if (b >= m) {
            res += n * (b / m);
            b %= m;
        }
        long long y_max = a * n + b;
        if (y_max < m) break;
        n = y_max / m;
        b = y_max % m;
        swap(m, a);
    }
    return res;
}
