# Binary Lifting — Path Queries

**Type:** Tree / Binary Lifting / Sparse Table  
**Complexity:** O(n log n) build, O(log n) per query

## Overview

Extends standard **binary lifting LCA** to support **path aggregate queries** (max edge weight, min edge weight, sum of edge weights) on the path between any two nodes in a weighted tree.

Each node stores sparse-table arrays for the path **from that node up to its 2^k-th ancestor**, enabling O(log n) path queries by lifting both endpoints to their LCA.

> [!NOTE]  
> This complements the existing `lowest_common_ancestor` snippet. Use this when you need path aggregates in addition to LCA.

## API

| Method | Description |
|---|---|
| `PathLifting(n, root)` | Initialize for `n` nodes rooted at `root` (default 0). Call `add_edge`, then `build()`. |
| `add_edge(u, v, w)` | Add weighted undirected tree edge. Call before `build()`. |
| `build()` | Run DFS from `root` and build the sparse table. |
| `lca(u, v)` | Returns the LCA of nodes `u` and `v` |
| `max_on_path(u, v)` | Maximum edge weight on the path u → v |
| `min_on_path(u, v)` | Minimum edge weight on the path u → v |
| `sum_on_path(u, v)` | Sum of edge weights on the path u → v |
| `kth_ancestor(u, k)` | The k-th ancestor of `u` (0-indexed); `-1` if `k > depth[u]` |

## Notes

- **Edge weights** are stored on nodes (`node_val[v]` = weight of edge from `v` to its parent). The root's `node_val` is 0.
- Path from `u` to `v`: lift both to LCA, aggregate both halves, combine (max of maxes, min of mins, sum of sums).
- The LCA node's edge to its own parent is **excluded** (lifted by `depth[u] - depth[lca]` steps, not one more).
- **kth ancestor**: useful for centroid decomposition, heavy-light preprocessing, or jump-pointer problems.
- For **node weights** instead of edge weights, store the node value at `node_val[v]` and adjust the LCA logic to include/exclude LCA's value as needed.
