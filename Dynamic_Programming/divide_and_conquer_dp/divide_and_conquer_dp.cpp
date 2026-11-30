// Divide and Conquer DP optimization
// Use when: dp[i][j] = min over k<=j of (dp[i-1][k] + cost(k,j))
//           and opt(i,j) <= opt(i,j+1)  (monotone optimal split points)
// cost(k,j): user-defined cost function
// Fills dp[layer][j] given dp[layer-1]
//
// Usage: provide cost function, call solve()

template<class CostFn>
struct DnCDP {
    int n, layers;
    CostFn cost;
    vector<vector<long long>> dp;

    static constexpr long long INF = 4e18;

    DnCDP(int n, int layers, CostFn cost)
        : n(n), layers(layers), cost(cost),
          dp(layers + 1, vector<long long>(n + 1, INF))
    {
        // Base case: 0 layers, 0 cost to reach column 0
        dp[0][0] = 0;
    }

    // Recursive D&C helper.
    // Fills dp[layer][lo..hi], given that the optimal split for this range
    // lies in [opt_lo, opt_hi].
    void dnc_solve(int lo, int hi, int opt_lo, int opt_hi,
                   int layer,
                   const vector<long long>& dp_prev,
                   vector<long long>& dp_cur)
    {
        if (lo > hi) return;
        int mid = (lo + hi) / 2;
        int best_k = opt_lo;
        long long best_val = INF;

        int k_hi = min(mid, opt_hi);
        for (int k = opt_lo; k <= k_hi; ++k) {
            if (dp_prev[k] == INF) continue;
            long long val = dp_prev[k] + cost(k, mid);
            if (val < best_val) {
                best_val = val;
                best_k = k;
            }
        }

        dp_cur[mid] = best_val;
        dnc_solve(lo, mid - 1, opt_lo, best_k, layer, dp_prev, dp_cur);
        dnc_solve(mid + 1, hi, best_k, opt_hi, layer, dp_prev, dp_cur);
    }

    // Fill all layers using D&C optimization.
    // After calling solve(), dp[i][j] holds the optimal cost for layer i, column j.
    void solve() {
        for (int i = 1; i <= layers; ++i) {
            dnc_solve(0, n, 0, n, i, dp[i - 1], dp[i]);
        }
    }
};

// Convenience factory (deduces CostFn automatically)
template<class CostFn>
DnCDP<CostFn> make_dnc_dp(int n, int layers, CostFn cost) {
    return DnCDP<CostFn>(n, layers, cost);
}
