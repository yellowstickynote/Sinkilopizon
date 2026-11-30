# Maximum Bipartite Matching (Kuhn's Algorithm)

**Type:** `BipartiteMatching` · **Complexity:** `O(V · E)` worst-case (very fast in practice), `O(V + E)` space

## Overview

Finds a **maximum cardinality bipartite matching** between left vertices `0..n-1` and right vertices `0..m-1` using Kuhn's augmenting-path DFS. Simple, compact, and easy to adapt for weighted or lexicographically ordered matchings.

## API

| Member | Effect |
|--------|--------|
| `BipartiteMatching(n, m)` | Initialize bipartite graph with `n` left and `m` right nodes (0-based). |
| `add_edge(u, v)` | Add edge from left node `u` (`0..n-1`) to right node `v` (`0..m-1`). |
| `run()` | Compute and return the maximum matching size. |
| `match_l[u]` | Matched right vertex for left node `u`, or `-1` if unmatched. |
| `match_r[v]` | Matched left vertex for right node `v`, or `-1` if unmatched. |

## Notes

- By **König's theorem**, in any bipartite graph:
  - Minimum vertex cover size = maximum matching size.
  - Maximum independent set size = `(n + m) - max_matching`.
  - Minimum path cover in a DAG = `N - max_matching` (split each vertex `v` into `v_out` on left and `v_in` on right).
- For very large dense graphs (`n, m ≥ 10^4`, `E ≥ 10^5`) where Kuhn can be slow, use `Dinic` (`O(E √V)`) instead.
