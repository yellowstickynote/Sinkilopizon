# Kruskal Reconstruction Tree (Reachability Tree)

**Type:** `KruskalTree` · **Complexity:** build `O((n + m) log n)`, `lca` / `bottleneck` / `max_reachable_ancestor` `O(log n)`

## Overview

Builds the **Kruskal Reconstruction Tree** (KRT) of an undirected weighted graph (`0..n-1` original leaves, internal nodes `n..nodes-1` representing MST merges with edge weight `val[id]`). Converts path-bottleneck queries and "all nodes reachable using edges `≤ limit`" queries into standard LCA and subtree-interval queries on a binary tree. Nodes are **0-based**.

## API

| Member | Effect |
|--------|--------|
| `KruskalTree(n)` | Initialize for `n` vertices `0 … n - 1`. |
| `add_edge(u, v, w)` | Add undirected weighted edge `(u, v, w)`. |
| `build(min_bottleneck = true)` | Build KRT ascending (`min` max-edge) or descending (`max` min-edge). |
| `same_component(u, v)` | Returns `true` if `u` and `v` are connected. |
| `lca(u, v)` | LCA in the KRT (`-1` if disconnected). |
| `bottleneck(u, v)` | Min-max (or max-min) edge weight between `u` and `v` (`0` if `u == v`). |
| `max_reachable_ancestor(u, limit)` | Highest ancestor `r` of `u` using only edges `≤ limit` (`≥ limit` when `!min_bottleneck`). |
| `tin_leaf[r]`, `tout_leaf[r]` | Half-open range `[tin_leaf[r], tout_leaf[r])` in `leaf_order` of original vertices in `r`'s subtree. |

## Notes

- Handles disconnected graphs cleanly as a forest of KRTs.
- To answer queries over vertices reachable from `u` with edges `≤ limit` (e.g., `k`-th smallest / range min / sum), run `r = kt.max_reachable_ancestor(u, limit)` and query `kt.leaf_order[kt.tin_leaf[r] .. kt.tout_leaf[r] - 1]` with a segment tree / wavelet tree.
- `max_reachable_ancestor` checks `p >= n` so negative edge weights work without clashing with leaf values.
