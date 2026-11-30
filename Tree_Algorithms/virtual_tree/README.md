# Virtual Tree (Auxiliary Tree)

**Type:** `VirtualTree` · **Complexity:** `O(n log n)` preprocessing, `O(k log k)` edge/node construction (`vadj` vector sized `n`)

## Overview

Given a subset of `k` key vertices in a tree, builds the **virtual (auxiliary) tree** containing those `k` nodes and all their pairwise LCAs, preserving ancestor-descendant relationships in `O(k log k)` sorting + stack construction. Uses iterative DFS (`tin` / `tout`) and binary-lifting LCA during preprocessing. Vertices are **0-based**.

## API

| Member | Effect |
|--------|--------|
| `VirtualTree(adj, root = 0)` | Precompute Euler tour (`tin`, `tout`, `depth`) and binary lifting table on `adj`. |
| `is_ancestor(u, v)` | Returns `true` iff `u` is an ancestor of `v`. |
| `lca(u, v)` | Lowest common ancestor of `u` and `v`. |
| `dfs_before(u, v)` | Comparator (`tin[u] < tin[v]`) for DFS entry order. |
| `build(nodes)` | Build virtual tree for key list `nodes`; returns `{vadj, active_nodes}`. |

## Notes

- `nodes` returned in the pair (`active_nodes`) is sorted by DFS entry time `tin`, deduplicated, and includes all pairwise LCAs (`active_nodes[0]` is the virtual root).
- `vadj` is an undirected adjacency list of size `n` indexed by original vertex IDs (with edges only among `active_nodes`). If `n` is huge and `∑ k` is queried many times, avoid allocating a fresh `vector<vector<int>>(n)` per query by reusing a cleared adjacency list over `active_nodes`.
- For DP on the virtual tree, compute distances between parent `u` and child `v` using `depth[v] - depth[u]`.
