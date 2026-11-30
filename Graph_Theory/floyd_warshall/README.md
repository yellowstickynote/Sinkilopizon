# Floyd–Warshall All-Pairs Shortest Paths

**Type:** `FloydWarshall` · **Complexity:** `O(n^3)` time, `O(n^2)` space

## Overview

Computes shortest paths between **all pairs** of vertices in a directed weighted graph (`n ≤ 500`), supporting negative edge weights and detecting negative cycles between any pair `(u, v)`. Parallel edges are resolved by keeping the minimum weight. Vertices are **0-based**.

## API

| Member | Effect |
|--------|--------|
| `FloydWarshall(n)` | Initialize `n × n` distance matrix (`dist[i][i] = 0`, others `INF = 1e18`). |
| `add_edge(u, v, w)` | Set directed edge `u → v` keeping `min(dist[u][v], w)`. |
| `run()` | Run `O(n^3)` DP over intermediate vertices `k = 0..n-1`. |
| `dist[u][v]` | Shortest distance from `u` to `v` (`INF` if unreachable; `< 0` on `dist[k][k]` indicates negative cycle). |
| `has_neg_cycle(u, v)` | Returns `true` if a path `u ~> k ~> v` passes through some negative cycle at `k`. |

## Notes

- For undirected edges, call both `add_edge(u, v, w)` and `add_edge(v, u, w)`.
- If negative cycles exist, values in `dist` can shrink exponentially in `n` (down to `-4e18` or lower); avoid calling `run()` when edge weights are huge and negative cycles are unbounded, or clamp `dist[i][j] = max(dist[i][j], -INF)`.
- For **transitive closure** (reachability), replace `dist` with `bitset<N>` per row (`O(n^3 / 64)`).
