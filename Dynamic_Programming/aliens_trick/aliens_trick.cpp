// WQS Binary Search (Aliens Trick)
// Use when: you want to minimize cost with EXACTLY K groups/segments/items,
//           and the optimal cost as a function of K is CONVEX.
//
// Core idea: add a penalty λ per group used, then solve the UNCONSTRAINED
// problem. Binary search on λ finds the right penalty so that the optimal
// solution naturally uses exactly K groups.
//
// solve(lambda) must return pair<long long, int> = {min_cost, groups_used}
//   min_cost:    optimal total cost when each group incurs extra penalty λ
//   groups_used: number of groups in that optimal solution
//
// Returns the optimal cost for exactly K groups (penalty already removed).

template<class F>
long long aliens(long long lo, long long hi, int K, F solve) {
    // We binary-search for the smallest λ in [lo, hi] such that
    // solve(λ).second <= K.
    long long lambda = 0;
    while (lo < hi) {
        lambda       = lo + (hi - lo) / 2;
        auto [c, g] = solve(lambda);
        if (g <= K)
            hi = lambda;
        else
            lo = lambda + 1;
    }
    // At lo = hi = optimal λ*, groups_used may still be != K due to ties.
    // Recover exact cost by subtracting penalty for K groups.
    auto [cost, groups] = solve(lo);
    return cost - (long long)lo * K;
}

// ---------------------------------------------------------------------------
// Usage pattern (do NOT include in paste — illustrative only):
//
//   // Example: split array a[0..n-1] into exactly K non-empty contiguous
//   // segments, minimizing sum of (segment_sum)^2.
//   //
//   // auto solve = [&](long long lam) -> pair<long long,int> {
//   //     // dp[j] = min cost to partition a[0..j-1] with any #groups, penalty lam/group
//   //     vector<long long> dp(n+1, 4e18); vector<int> cnt(n+1,0);
//   //     dp[0] = 0; cnt[0] = 0;
//   //     // ... (use CHT or D&C for inner loop) ...
//   //     return {dp[n], cnt[n]};
//   // };
//   // long long ans = aliens(0, 2e9, K, solve);
// ---------------------------------------------------------------------------
