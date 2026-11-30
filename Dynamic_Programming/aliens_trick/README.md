# Aliens Trick (WQS Binary Search)

**Type:** `aliens(lo, hi, K, solve)` · **Complexity:** `O(log(hi - lo) · T_solve)`

## Overview

Also known as **Lagrange multiplier / WQS binary search**. Solves optimization problems asking for the minimum cost using **exactly `K` groups/segments/items** when the optimal cost function `f(k)` is **convex** in `k`. By adding a per-group penalty `λ` and solving the unconstrained DP (`solve(λ) -> {min_cost, groups_used}`), binary search finds the smallest `λ` in `[lo, hi]` with `groups_used ≤ K`, then subtracts `λ * K` to recover `f(K)` — even when collinear points cause ties in `groups_used`.

## API

| Function | Effect |
|----------|--------|
| `aliens(lo, hi, K, solve)` | Binary-searches `λ ∈ [lo, hi]` and returns the minimum unconstrained cost for `K` groups (penalty removed). |

`solve(lambda)` must return `pair<long long, int>` = `{min_penalized_cost, groups_used}`.

## Usage

```cpp
auto solve = [&](long long lam) -> pair<long long, int> {
    // Unconstrained DP where each group adds +lam to total cost
    // Break ties deterministically (e.g. minimize groups_used on equal cost)
    return {dp[n], cnt[n]};
};
long long ans = aliens(0, (long long)1e12, K, solve);
```

## Notes

- **Convexity requirement:** `f(k + 1) - f(k) ≥ f(k) - f(k - 1)` for minimization (for maximization over a concave `f(k)`, negate costs or flip the comparison).
- **Tie-breaking:** When multiple counts achieve the same penalized cost, consistently prefer **fewer groups** (`<` rather than `<=` only when strictly better, or minimizing `cnt` on ties) so `solve(λ).second` is monotone non-increasing in `λ`.
- Make sure `[lo, hi]` covers the steepest possible slope `f(k) - f(k + 1)` (negative `lo` may be needed if `f` can decrease with more groups).
