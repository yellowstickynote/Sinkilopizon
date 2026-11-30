# Euler Path / Circuit (Hierholzer's Algorithm)

**Type:** `EulerPath` · **Complexity:** `O(V + E)` time and space

## Overview

Finds an **Eulerian path or circuit** (visiting every edge **exactly once**) in either an **undirected** or **directed** graph using iterative **Hierholzer's algorithm**. Validates degree parity / in-out balance, automatically selects the required starting vertex for an open Euler path, and verifies that all edges belong to a single connected component. Vertices are **0-based**.

## API

| Member | Effect |
|--------|--------|
| `EulerPath(n, directed = false)` | Initialize graph on `n` nodes (undirected by default). |
| `add_edge(u, v)` | Add an edge `(u, v)` (or directed `u → v`). |
| `find(start)` | Return vertex sequence of length `E + 1`, or `{}` if no Euler path/circuit exists. |

## Notes

- **Undirected conditions:** every vertex has even degree (circuit), or exactly two have odd degree (path; `start` is overridden to an odd-degree vertex).
- **Directed conditions:** `deg_out[v] == deg_in[v]` everywhere (circuit), or one vertex has `deg_out - deg_in == 1` and one has `deg_in - deg_out == 1` (path; `start` is overridden to the `+1` vertex).
- For Euler circuits, pass a vertex `start` with degree `> 0` (unless `E == 0`); if `start` is an isolated vertex while edges exist elsewhere, `find(start)` returns `{}`.
- Multi-edges and self-loops are handled cleanly via per-edge `used_edge[id]` flags.
