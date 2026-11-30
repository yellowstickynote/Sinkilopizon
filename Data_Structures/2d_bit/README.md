# 2D Fenwick Tree (2D Binary Indexed Tree)

**Type:** `BIT2D<T>` · **Complexity:** build `O(n · m)`, point update / rectangle sum `O(log n · log m)`, space `O(n · m)`

## Overview

A 2D Binary Indexed Tree supporting **point additions** and **2D rectangle prefix/submatrix sum queries** over an `n × m` grid. All indices `(r, c)` are **0-based**, and rectangle queries `[r1, r2] × [c1, c2]` are **closed**.

## Template parameters

- `T` — element / sum type (defaults to `long long`).

## API

| Member | Effect |
|--------|--------|
| `BIT2D(n, m)` | Empty `n × m` 2D BIT initialized to `0`. |
| `BIT2D(grid)` | Build from a 2D `vector<vector<T>>` in `O(n · m)`. |
| `add(r, c, val)` | Add `val` to cell `(r, c)`. |
| `pref(r, c)` | Sum over rectangle `[0, r] × [0, c]` (`0` if `r < 0` or `c < 0`). |
| `query(r1, c1, r2, c2)` | Sum over closed rectangle `[r1, r2] × [c1, c2]` (`0` if empty). |

## Notes

- All coordinates are 0-based; `r1 > r2` or `c1 > c2` safely returns `0`.
- `query` uses 2D inclusion-exclusion over `pref`.
- For large sparse coordinate grids (`N ≤ 10^9`), compress coordinates first or use an offline sweep with a 1D Fenwick tree to avoid `O(n · m)` memory.
