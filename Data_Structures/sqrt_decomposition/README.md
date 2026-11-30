# Square Root Decomposition

**Type:** Range Query / Range Update | **Complexity:** O(√n) per query and update, O(n) build

## Overview

**Block decomposition** divides an array of size n into blocks of size ~√n. Each block maintains a precomputed aggregate (here: sum) and a lazy pending value for whole-block range updates. Partial blocks at the boundary of a range are handled element-by-element; full blocks in the interior use the precomputed aggregate.

> [!TIP]
> Use sqrt decomposition when: (1) the query/update logic is too complex for a segment tree, (2) offline processing isn't possible, (3) you need a quick correct implementation under time pressure. For standard range sum/update, prefer a segment tree with lazy propagation for O(log n).

## API

| Method | Description | Complexity |
|---|---|---|
| `SqrtDecomp(vector<long long> arr)` | Build with block size ⌈√n⌉ | O(n) |
| `update(int pos, long long val)` | Point add: `arr[pos] += val` | O(1) |
| `query(int l, int r)` | Range sum (point-update mode, no lazy) | O(√n) |
| `range_update(int l, int r, long long val)` | Range add: `arr[l..r] += val` | O(√n) |
| `range_query(int l, int r)` | Range sum (after range updates, uses lazy) | O(√n) |
| `point_query(int pos)` | Single element value (accounts for lazy) | O(1) |

## Notes

- **Mixing modes:** `query()` ignores `lazy[]`; use `range_query()` when `range_update()` has been called.
- **Block size tuning:** Default √n is optimal for equal read/write mixes. Increase block size if updates are rare; decrease if queries dominate.
- **Custom aggregates:** Replace `block_sum` with any associative aggregate (min, max, GCD) and adapt `query`/`update` accordingly — this is the main advantage over segment trees for exotic operations.
- **Example:**
  ```cpp
  SqrtDecomp sd({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});
  sd.range_update(2, 7, 5);          // add 5 to indices 2..7
  long long s = sd.range_query(1, 8); // sum of indices 1..8
  ```
