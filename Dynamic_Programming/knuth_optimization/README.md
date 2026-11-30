# Knuth's Optimization

**Type: Interval DP Optimization | Complexity: O(N²) time, O(N²) space**

## Overview

Knuth's optimization applies to interval DP of the form:

```
dp[i][j] = min over i ≤ k < j of (dp[i][k] + dp[k+1][j] + cost(i, j))
dp[i][i]  = 0
```

It reduces the naive **O(N³)** to **O(N²)** by exploiting the **monotonicity of optimal split points**:

```
opt[i][j-1] ≤ opt[i][j] ≤ opt[i+1][j]
```

This follows when `cost` satisfies the **quadrangle inequality (QI)**:

```
cost(a, c) + cost(b, d) ≤ cost(a, d) + cost(b, c)   for all a ≤ b ≤ c ≤ d
```

## API

### Free function
| Call | Description |
|------|-------------|
| `knuth(n, cost)` | Returns `dp` table (n×n). `dp[0][n-1]` is the answer. `cost(i,j)` → `long long`. |

### Struct `KnuthDP<CostFn>`
| Member | Description |
|--------|-------------|
| `KnuthDP(n, cost)` | Constructor — runs `solve()` immediately. |
| `.dp[i][j]` | Optimal cost for interval `[i, j]`. |
| `.opt[i][j]` | Optimal split point for interval `[i, j]`. |
| `.reconstruct(l, r, visitor)` | DFS split-point traversal; calls `visitor(l, r, k)` at each split. |

## Notes

- **Quadrangle Inequality check:** if `cost(i,j) = w[j] - w[i]` (prefix differences), or for "matrix chain"-style costs, QI often holds. Verify on small cases.
- **Interval indexing:** 0-based, closed intervals `[i, j]` with `0 ≤ i ≤ j < n`.
- **Connection to D&C DP:** Knuth is for interval DP (symmetric splits); D&C DP is for 1D1D DP (layered transitions). Both exploit opt-monotonicity.
- **Classic problems:** Optimal BST, matrix chain multiplication, stone merging, optimal polygon triangulation.

```
Time:  O(N²)
Space: O(N²)
```
