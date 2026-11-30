# Disjoint Set Union with Rollback

**Type:** `DSURollback` · **Complexity:** `O(log n)` per `find` / `unite`, `O(1)` per `undo`

## Overview

Union-Find using **union by size without path compression**, keeping tree height `O(log n)` and logging every merge on a stack so updates can be rolled back to any earlier `snapshot()`. Essential for **offline dynamic connectivity** (segment tree over time) and divide-and-conquer on queries. Elements are **0-based**.

## API

| Member | Effect |
|--------|--------|
| `DSURollback(n)` | Initialize `n` singleton sets `0 … n - 1` (`comps = n`). |
| `init(n)` | Reset to `n` singleton sets and clear rollback history. |
| `find(x)` | Root of `x`'s component in `O(log n)` (no path compression). |
| `same(a, b)` | Returns `true` if `a` and `b` are in the same component. |
| `size(x)` | Size of the component containing `x`. |
| `comps` | Current number of connected components. |
| `snapshot()` | Return current history checkpoint index. |
| `unite(a, b)` | Merge `a` and `b` (records a history entry even on no-op); returns `true` if merged. |
| `undo()` | Revert the most recent `unite()` call. |
| `rollback(snap)` | Revert all `unite()` calls back to checkpoint `snap`. |

## Usage (Offline Dynamic Connectivity)

```cpp
int snap = dsu.snapshot();
for (auto [u, v] : tree[node]) dsu.unite(u, v);
// recurse or answer queries at leaf
dsu.rollback(snap);
```

## Notes

- Path compression is intentionally omitted so `undo()` runs in `O(1)` without extra pointer logs.
- Every `unite()` pushes onto `hist` (storing `{-1, -1}` if already united), so `undo()` and `rollback(snap)` match `unite()` calls 1-to-1.
