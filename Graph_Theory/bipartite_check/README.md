# Bipartite Check

**Type:** Graph Theory / BFS Coloring  
**Complexity:** O(V + E) time, O(V) space

## Overview

A graph is **bipartite** if its vertices can be 2-colored such that no two adjacent vertices share the same color — equivalently, it contains **no odd-length cycles**.

This struct performs a **BFS-based 2-coloring** over all connected components. If a conflict is found, it records the offending edge and can reconstruct an **odd cycle** for debugging or proof purposes.

## API

| Method | Description |
|---|---|
| `BipartiteCheck(n)` | Initialize for `n` nodes (0-indexed) |
| `add_edge(u, v)` | Add an undirected edge between `u` and `v` |
| `check()` | Returns `true` if bipartite; populates `color[]` and `par[]` |
| `odd_cycle()` | Returns one odd cycle as a vertex list; empty if bipartite. Call after `check()` |

**Fields after `check()`:**

| Field | Description |
|---|---|
| `color[v]` | Color (0 or 1) of vertex `v`; `-1` if unvisited (isolated) |
| `is_bipartite` | Whether the whole graph is bipartite |

## Notes

- Handles **disconnected graphs**: iterates over all components.
- **Prerequisite for bipartite matching**: use `color[]` to identify the two sides (left = color 0, right = color 1).
- **Odd cycle detection** uses BFS parent-tracing from both endpoints of a conflicting edge back to their lowest common ancestor in the BFS tree.
- A graph is bipartite iff it is **2-colorable** iff it has **no odd cycles** iff it has no odd-length closed walks.
