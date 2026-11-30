// Interval DP: dp[l][r] = min over l <= k < r of (dp[l][k] + dp[k+1][r] + cost(l, r))
// Complexity: O(n^3) time, O(n^2) space. Intervals are 0-indexed [0..n-1].

template <class CostFn>
struct IntervalDP {
    int n;
    CostFn cost;
    vector<vector<long long>> dp;
    vector<vector<int>> opt;

    static constexpr long long INF = 4e18;

    IntervalDP(int n, CostFn cost)
        : n(n), cost(cost), dp(n, vector<long long>(n, INF)), opt(n, vector<int>(n, -1)) {
        solve();
    }

    void solve() {
        for (int i = 0; i < n; i++) {
            dp[i][i] = 0;
            opt[i][i] = i;
        }
        for (int len = 2; len <= n; len++) {
            for (int l = 0; l + len - 1 < n; l++) {
                int r = l + len - 1;
                long long c = cost(l, r);
                for (int k = l; k < r; k++) {
                    long long val = dp[l][k] + dp[k + 1][r] + c;
                    if (val < dp[l][r]) {
                        dp[l][r] = val;
                        opt[l][r] = k;
                    }
                }
            }
        }
    }

    template <class Visitor>
    void reconstruct(int l, int r, Visitor&& visitor) const {
        if (l >= r) return;
        int k = opt[l][r];
        visitor(l, r, k);
        reconstruct(l, k, visitor);
        reconstruct(k + 1, r, visitor);
    }
};

template <class CostFn>
vector<vector<long long>> interval_dp(int n, CostFn cost) {
    return IntervalDP<CostFn>(n, cost).dp;
}
