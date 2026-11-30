# Divide and Conquer DP

**Type: DP Optimization | Complexity: O(n log n) per layer**

## Overview

Divide and Conquer DP optimization applies when a DP transition has **monotone optimal split points**:

```
dp[i][j] = min over k ≤ j of (dp[i-1][k] + cost(k, j))
```

If `opt(i, j)` is the optimal `k` for state `(i, j)`, the optimization requires:

```
opt(i, j) ≤ opt(i, j+1)
```

This monotonicity lets us recurse on the midpoint and restrict the search range for each half, reducing the per-layer complexity from **O(n²)** to **O(n log n)**.

## API

| Symbol | Description |
|--------|-------------|
| `DnCDP<CostFn>(n, layers, cost)` | Constructor. `n` = number of columns (0..n), `layers` = number of DP layers (1..layers). |
| `.solve()` | Fills `dp[1..layers][0..n]` bottom-up using D&C. |
| `.dp[i][j]` | Optimal cost at layer `i`, column `j`. |
| `make_dnc_dp(n, layers, cost)` | Factory; deduces `CostFn` automatically. |
| `dnc_solve(lo, hi, opt_lo, opt_hi, layer, dp_prev, dp_cur)` | Internal recursive helper (accessible for custom usage). |

`CostFn` must be callable as `cost(k, j)` returning `long long`.

## Notes

- **Prerequisite:** `opt(i, j) ≤ opt(i, j+1)` must hold. This is often implied by the **concave/convex SMAWK** property of the cost function (e.g., cost satisfies the quadrangle inequality or inverse quadrangle inequality).
- **Base case:** `dp[0][0] = 0`; all other `dp[0][j] = INF`. Adjust for your problem.
- **Layers:** Corresponds to "at most `layers` segments/groups" type problems.
- **Common problems:** Divide array into K segments minimizing total cost, 1D1D DP with monotone opt.
- The standalone `dnc_solve` helper can be called directly if you manage the `dp` arrays yourself.

```
Time:  O(layers × n log n)
Space: O(layers × n)
```
