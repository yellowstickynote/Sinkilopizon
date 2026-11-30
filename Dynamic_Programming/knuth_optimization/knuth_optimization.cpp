// Knuth's Optimization for Interval DP
// Use when: dp[i][j] = min over i<=k<j of (dp[i][k] + dp[k+1][j] + cost(i,j))
//           and cost satisfies the quadrangle inequality:
//             cost(a,c) + cost(b,d) <= cost(a,d) + cost(b,c)  for a<=b<=c<=d
//           which implies: opt[i][j-1] <= opt[i][j] <= opt[i+1][j]
//
// Reduces O(N^3) interval DP to O(N^2).
//
// cost(i,j): user-defined (must satisfy quadrangle inequality)
// n: number of elements; intervals are 0-indexed [0..n-1]

template<class CostFn>
vector<vector<long long>> knuth(int n, CostFn cost) {
    constexpr long long INF = 4e18;

    vector<vector<long long>> dp(n, vector<long long>(n, INF));
    vector<vector<int>>       opt(n, vector<int>(n, 0));

    // Base case: single elements
    for (int i = 0; i < n; ++i) {
        dp[i][i]  = 0;
        opt[i][i] = i;
    }

    // Fill by increasing interval length
    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i + len - 1 < n; ++i) {
            int j   = i + len - 1;
            int lo  = opt[i][j - 1];
            int hi  = (j > i + 1) ? opt[i + 1][j] : j - 1;
            hi      = min(hi, j - 1);

            dp[i][j] = INF;
            for (int k = lo; k <= hi; ++k) {
                long long val = dp[i][k] + dp[k + 1][j] + cost(i, j);
                if (val < dp[i][j]) {
                    dp[i][j]  = val;
                    opt[i][j] = k;
                }
            }
        }
    }

    return dp;
    // dp[0][n-1] is the answer for the full range.
    // opt table is local; expose it via a struct wrapper if split points are needed.
}

// Struct variant that also exposes the opt table and split-point reconstruction.
template<class CostFn>
struct KnuthDP {
    int n;
    CostFn cost;
    vector<vector<long long>> dp;
    vector<vector<int>>       opt;

    static constexpr long long INF = 4e18;

    KnuthDP(int n, CostFn cost) : n(n), cost(cost),
        dp(n, vector<long long>(n, INF)),
        opt(n, vector<int>(n, 0))
    {
        solve();
    }

    void solve() {
        for (int i = 0; i < n; ++i) {
            dp[i][i]  = 0;
            opt[i][i] = i;
        }
        for (int len = 2; len <= n; ++len) {
            for (int i = 0; i + len - 1 < n; ++i) {
                int j  = i + len - 1;
                int lo = opt[i][j - 1];
                int hi = (j > i + 1) ? opt[i + 1][j] : j - 1;
                hi     = min(hi, j - 1);

                dp[i][j] = INF;
                for (int k = lo; k <= hi; ++k) {
                    long long val = dp[i][k] + dp[k + 1][j] + cost(i, j);
                    if (val < dp[i][j]) {
                        dp[i][j]  = val;
                        opt[i][j] = k;
                    }
                }
            }
        }
    }

    // Reconstruct the optimal split points for interval [l, r].
    // Calls visitor(l, r, split_k) for each split.
    void reconstruct(int l, int r, auto& visitor) {
        if (l >= r) return;
        int k = opt[l][r];
        visitor(l, r, k);
        reconstruct(l, k, visitor);
        reconstruct(k + 1, r, visitor);
    }
};
