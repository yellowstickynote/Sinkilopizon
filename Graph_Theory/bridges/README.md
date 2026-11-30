# Bridges & 2-Edge-Connected Components

**Type:** `Bridges` · **Complexity:** `O(n + m)`

## Overview

Finds all **bridges** (cut edges) in an undirected graph using Tarjan's discovery/low-link DFS (`low[to] > tin[v]`). Tracks edge IDs so **parallel (multi-) edges** are handled accurately (parallel edges are never bridges). Also constructs the **bridge-block tree** of 2-edge-connected components via `build_bridge_tree()`. Nodes are **0-based**.

## API

| Member | Effect |
|--------|--------|
| `Bridges(n)` | Create an undirected graph on `n` vertices. |
| `add_edge(u, v)` | Add an undirected edge `(u, v)`. |
| `find_bridges()` | Compute all bridges; populates `bridges` and `is_bridge[id]`. |
| `build_bridge_tree()` | Run `find_bridges()`, assign `comp_id[v]`, build `tree`, and return component count. |
| `bridges` | `vector<pair<int, int>>` of bridge endpoints. |
| `is_bridge[id]` | `true` iff the `id`-th added edge is a bridge. |
| `comp_id[v]` | 2-edge-connected component ID (`0 … comps - 1`) of vertex `v`. |
| `tree` | Adjacency list of the compressed bridge forest (`comps` nodes). |

## Notes

- Handles disconnected graphs, multi-edges, and self-loops safely.
- In a disconnected graph, `tree` is a forest of trees (one per connected component of the original graph).
