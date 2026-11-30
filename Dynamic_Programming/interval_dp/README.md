# Interval DP

**Type:** `IntervalDP<CostFn>` · **Complexity:** `O(n^3)` time, `O(n^2)` space

## Overview

General `O(n^3)` **interval dynamic programming** over contiguous closed subarrays `[l, r]` (`0 ≤ l ≤ r < n`), ordered by increasing interval length:

```
dp[l][r] = min_{l <= k < r} (dp[l][k] + dp[k + 1][r] + cost(l, r))
dp[i][i] = 0
```

Tracks `opt[l][r]` so the optimal split tree can be reconstructed cleanly. If `cost` satisfies the quadrangle inequality, use `KnuthDP` instead for `O(n^2)`.

## API

| Member | Effect |
|--------|--------|
| `IntervalDP(n, cost)` | Construct and solve for `[0..n-1]` using `cost(l, r)` returning `long long`. |
| `dp[l][r]` | Optimal cost for merging/splitting interval `[l, r]`. |
| `opt[l][r]` | Optimal split index `k` (`l ≤ k < r`) achieving `dp[l][r]`. |
| `reconstruct(l, r, visitor)` | Recursively calls `visitor(l, r, k)` across optimal splits. |
| `interval_dp(n, cost)` | Convenience function returning the filled `dp` table. |

## Notes

- Typical constraint: `n ≤ 500`.
- For problems where `cost` depends on the split `k` (e.g., matrix chain multiplication `r_l * c_k * c_r`), move `cost(l, k, r)` inside the `k` loop.
- For shrinking/palindrome interval DP (`dp[l][r]` from `dp[l+1][r-1]`), keep the same increasing-`len` loop order.
