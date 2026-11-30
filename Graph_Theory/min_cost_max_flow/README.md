# Min-Cost Max-Flow (MCMF)

**Type:** `MCMF` · **Complexity:** `O(F · V · E)` worst-case (fast in practice via SPFA), `O(V + E)` space

## Overview

Finds the **maximum flow** from `s` to `t` of **minimum total cost** in a directed residual network using successive shortest augmenting paths via **SPFA** (Bellman–Ford with a queue). Supports **negative-cost** edges (provided no negative-cost cycle is reachable initially). Vertices are **0-based**.

## API

| Member | Effect |
|--------|--------|
| `MCMF(n)` | Create flow network with `n` vertices `0 … n - 1`. |
| `add_edge(u, v, cap, cost)` | Add directed edge `u → v` with capacity `cap` and per-unit cost `cost` (plus residual edge). |
| `run(s, t)` | Send maximum flow from `s` to `t`; returns `{max_flow, min_cost}`. |

## Notes

- For undirected edges with capacity `cap` and cost `cost`, add two directed edges: `add_edge(u, v, cap, cost)` and `add_edge(v, u, cap, cost)` (since pushing backwards still pays `+cost`, do not reuse the single reverse residual edge).
- **Minimum-cost flow of fixed size `K`:** add a dummy super-source `S` with edge `(S → s, cap = K, cost = 0)` and call `run(S, t)`.
- **Minimum-cost feasible flow (possibly `< max_flow`):** stop augmenting early once `dist[t] >= 0` if negative-cost flow is beneficial and further positive-cost flow is optional.
- Assumes no negative-cost cycles exist in the initial graph.
