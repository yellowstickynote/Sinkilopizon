# Segment Tree Beats

**Type:** `SegTreeBeats` · **Complexity:** build `O(n)`, `update_add` / `query_sum` / `query_max` `O(log n)`, `update_chmin` amortized `O(log n)` (or `O(log^2 n)` combined with `update_add`)

## Overview

Ji Driver's **Segment Tree Beats** supporting range `chmin` (`a[i] = min(a[i], v)`), range addition (`a[i] += v`), range sum queries, and range max queries on an array of `long long` values. Each node tracks the maximum (`max1`), strict second maximum (`max2`), and count of elements equal to `max1` (`max_cnt`), recursing only when `max2 < val < max1` cannot stop at the current node. Ranges are **closed `[l, r]`**, 0-based.

## API

| Member | Effect |
|--------|--------|
| `SegTreeBeats(arr)` | Build from `vector<long long> arr` (0-indexed). |
| `update_chmin(l, r, v)` | Set `a[i] = min(a[i], v)` for all `i ∈ [l, r]`. |
| `update_add(l, r, v)` | Add `v` to all `a[i]` for `i ∈ [l, r]`. |
| `query_sum(l, r)` | Sum of `a[l..r]`. |
| `query_max(l, r)` | Maximum of `a[l..r]`. |

## Notes

- Ranges are closed `[l, r]`, 0-based.
- `push_down` always applies `lazy_add` before `lazy_chmin` (`push_chmin` shifts `max1` and `sum` using `max_cnt`, keeping `max2` untouched when `val > max2`).
- `min1` is maintained in `Node` alongside `max1` / `max2`, making it easy to extend with `update_chmax` (`a[i] = max(a[i], v)`) and `query_min` if needed.
- Ensure `arr` is non-empty when constructing with a vector.
