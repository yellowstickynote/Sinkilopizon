# Persistent Segment Tree with Lazy Propagation

**Type:** `LazySegTree` · **Complexity:** build `O(n)`, range update / range query `O(log n)` time and space per version

## Overview

A top-down, node-based **persistent segment tree** supporting **range updates and range queries** across historical versions. Rather than mutating nodes on push-down (which would corrupt older versions or force extra node cloning), lazy tags are passed downward via an accumulator `lazy_acc` during queries and partially propagated via node cloning on updates. Ranges are **closed `[l, r]`**, 0-based.

## API

| Member | Effect |
|--------|--------|
| `LazySegTree(n)` | Initialize persistent tree over size `n` (creates sentinel node `0`). |
| `build(arr)` | Build initial tree from `vector<int> arr` and return initial root index. |
| `update(root, l, r, val)` | Add `val` to `[l, r]` branching from `root`; returns new version root index. |
| `query(root, l, r)` | Query aggregate over `[l, r]` in version `root`. |

## Customization

Edit the customization lines inside `LazySegTree`:

- `DEFAULT` — identity element for `merge` (default `0`).
- `merge(a, b)` — combine two child aggregates (default `a + b`).
- Lines marked `// customize` in `update` and `query` — how a lazy value affects a node of length `rx - lx` (default: range add + range sum).

## Notes

- Ranges are closed `[l, r]`, 0-based.
- Node `0` is reserved as the empty/default sentinel; store each returned `root` from `build` / `update` to query past versions.
- Note that the update/query customization assumes `lazy` commutes with `merge` and distributes over child segments (e.g. range add + range sum / min / max). For non-additive updates like range assign, clone children when pushing tags.
