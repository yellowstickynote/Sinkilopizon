# Compact C++ Max Flow Template (Dinic's Algorithm)

A minimal, copy-paste-ready C++ implementation of **Dinic's Algorithm** with current-arc optimization (\~45 lines).

## Complexity

Let $V$ be the number of vertices and $E$ be the number of edges.

| Graph Type | Time Complexity | 
| ----- | ----- | 
| General Networks | $O(V^2 E)$ | 
| Unit-Capacity Networks | $O(\min(V^{2/3}, E^{1/2}) \cdot E)$ | 
| Bipartite Matching | $O(E \sqrt{V})$ | 

* **Space Complexity:** $O(V + E)$

## API

* `Dinic<T> mf(n)` — Creates a 0-indexed network with $n$ vertices (`T` defaults to `long long`).

* `mf.add_edge(u, v, cap, rcap = 0)` — Adds edge $u \to v$ with capacity `cap` (set `rcap = cap` for an undirected edge).

* `mf.max_flow(s, t)` — Returns the maximum flow from `s` to `t`.

* `mf.in_min_cut(u)` — Returns `true` if vertex `u` is on the $S$-side of the minimum cut (call right after `max_flow(s, t)`).

## Compile & Run

```
g++ -std=c++17 -O2 dinic_max_flow.cpp -o max_flow && ./max_flow

```

### Output

```
Max Flow: 23
S-side of Min-Cut: 0 1 2 4

```

## Notes

* **Zero Extra Overhead for Min-Cut:** `in_min_cut(u)` reuses the final BFS `lvl` array directly, avoiding an extra graph traversal.

* **Inspecting Flow:** The residual capacity is stored in `e.cap`, while the reverse edge `g[e.to][e.rev].cap` accumulates the flow pushed along `e` (for directed edges with `rcap = 0`).