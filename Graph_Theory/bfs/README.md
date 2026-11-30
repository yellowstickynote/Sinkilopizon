# BFS & 0–1 BFS

**Type:** `BFS` · **Complexity:** `O(V + E)` time and space

## Overview

Supports both standard **unweighted BFS** (`w = 1` default) and **0–1 BFS** (edge weights `0` or `1`) using a `std::deque`: weight-`0` transitions push to the front, weight-`1` transitions push to the back, preserving shortest-path monotonicity without a priority queue. Vertices are **0-based**.

## API

| Member | Effect |
|--------|--------|
| `BFS(n)` | Initialize graph on `n` vertices `0 … n - 1`. |
| `add_edge(u, v, w = 1, directed = false)` | Add edge `(u, v)` with weight `w ∈ {0, 1}` (undirected by default). |
| `run(s)` | Compute shortest distances and parent pointers from `s`. |
| `dist[v]` | Shortest distance from `s` to `v` (`INF = 1e9` if unreachable). |
| `par[v]` | Parent of `v` in shortest-path tree (`-1` for `s` or unreachable). |
| `path(t)` | Reconstruct shortest path from `s` to `t` after `run(s)` (empty if unreachable). |

## Notes

- Edge weights must be `0` or `1`. For arbitrary non-negative weights, use `Dijkstra`.
- Set `directed = true` in `add_edge(u, v, w, true)` for directed graphs or 0–1 state graphs.
- For **multi-source BFS**, push all sources into the `deque` with `dist[src] = 0` before the `while (!dq.empty())` loop.
