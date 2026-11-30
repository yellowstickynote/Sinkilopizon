# Bellman–Ford Shortest Paths

**Type:** `BellmanFord` · **Complexity:** `O(V · E)` time, `O(V + E)` space

## Overview

Computes single-source shortest paths in a **directed** weighted graph that may contain **negative edge weights**, and detects whether any **negative-weight cycle** is reachable from the source `s`. Relaxes all edges `n` times (`n - 1` iterations for shortest paths + 1 extra iteration to check for further relaxation). Vertices are **0-based**.

## API

| Member | Effect |
|--------|--------|
| `BellmanFord(n)` | Initialize directed graph on `n` vertices `0 … n - 1`. |
| `add_edge(u, v, w)` | Add directed edge `u → v` with weight `w` (may be negative). |
| `run(s)` | Compute shortest distances from `s`; returns `false` if a reachable negative cycle exists. |
| `dist[v]` | Shortest distance from `s` to `v` (`INF = 1e18` if unreachable). |
| `par[v]` | Predecessor of `v` on the shortest-path tree (`-1` if none). |
| `has_neg_cycle()` | Returns `true` if `run(s)` detected a reachable negative cycle. |
| `path(t)` | Reconstruct shortest path `s → … → t` (empty if unreachable or cyclic). |

## Notes

- For undirected edges, call `add_edge(u, v, w)` and `add_edge(v, u, w)` (note that any negative undirected edge immediately forms a negative 2-cycle).
- If you need to detect negative cycles anywhere in the graph (not only reachable from a single source `s`), add a super-source connected to all vertices with weight `0` or initialize all `dist[i] = 0`.
- For non-negative weights, prefer `Dijkstra` (`O((V + E) log V)`).
