# Topological Sort (Kahn & DFS)

**Type:** `TopologicalSort` · **Complexity:** `O(V + E)` time and space

## Overview

Computes a **topological ordering** of a directed acyclic graph (DAG) with two built-in methods:
- **Kahn's algorithm (`run()`):** iterative BFS peeling zero-indegree nodes (easily adapted with a `priority_queue` for lexicographically smallest ordering).
- **DFS (`run_dfs()`):** 3-color cycle detection + reverse post-order.

Both return an empty vector if the graph contains a cycle. Vertices are **0-based**.

## API

| Member | Effect |
|--------|--------|
| `TopologicalSort(n)` | Initialize directed graph on `n` vertices `0 … n - 1`. |
| `add_edge(u, v)` | Add directed dependency `u → v` (`u` must appear before `v`). |
| `run()` | Run Kahn's BFS topological sort; returns `{}` if a cycle exists. |
| `run_dfs()` | Run 3-color DFS topological sort; returns `{}` if a cycle exists. |

## Notes

- Both `run()` and `run_dfs()` preserve `indeg` so they do not corrupt the graph state.
- For **lexicographically smallest topological order**, swap `queue<int> q` in `run()` with `priority_queue<int, vector<int>, greater<int>>`.
- Once ordered, run DAG DP along `order` (left-to-right for forward DP, reversed for backward DP).
