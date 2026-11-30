# Bitmask DP

**Type:** Dynamic Programming / Subset & Path DP · **Complexity:** `O(n^2 · 2^n)` for Hamiltonian path / TSP, `O(3^n)` for submask partition

## Overview

Standard bitmask DP templates for small `N ≤ 20`:
- **Hamiltonian Min Path (`hamiltonian_min_path`):** minimum-cost path visiting every vertex `0..n-1` exactly once (starting and ending at any vertex).
- **Traveling Salesperson (`tsp`):** minimum-cost cycle starting at `start`, visiting every vertex once, and returning to `start`.
- **Submask Partition (`min_subset_partition`):** partition `{0..n-1}` into disjoint subsets minimizing total `group_cost[sub]` using `O(3^n)` submask enumeration.

## API

| Function | Effect |
|----------|--------|
| `hamiltonian_min_path(dist)` | Min-cost simple path visiting all vertices (`>= 4e18` if unreachable). |
| `tsp(dist, start = 0)` | Min-cost tour visiting all vertices and returning to `start`. |
| `min_subset_partition(n, group_cost)` | Min-cost partition of `0..n-1` into subsets in `O(3^n)`. |

## Submask Iteration Pattern

```cpp
for (int sub = mask; sub; sub = (sub - 1) & mask) {
    // iterates over every non-empty submask of mask in decreasing order
}
```

## Notes

- Missing edges in `dist` should be initialized to `>= 4e18` (large `INF` avoiding addition overflow).
- `hamiltonian_min_path` and `tsp` run in `O(n^2 · 2^n)` time and `O(n · 2^n)` space (comfortable for `n ≤ 20`).
- `min_subset_partition` runs in `O(3^n)` because each element of `{0..n-1}` is either outside `mask`, in `mask ^ sub`, or in `sub` (comfortable for `n ≤ 15..16`).
