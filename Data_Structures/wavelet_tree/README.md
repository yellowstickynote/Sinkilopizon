# Wavelet Tree

**Type:** Static Array — Order Statistics | **Complexity:** O(n log V) build, O(log V) per query

## Overview

A **Wavelet Tree** partitions array values recursively by their median, enabling a wide range of order-statistic queries on static arrays in O(log V) time (V = value range). It is particularly effective for k-th smallest queries and frequency counting over sub-arrays.

Each tree node covers a value range `[lo, hi]` and stores prefix counts of how many elements in each prefix went to the left child (values ≤ mid). These counts enable efficient navigation down the tree for any query.

> [!NOTE]
> The array is **static** — wavelet trees do not support updates. For dynamic arrays, consider a persistent segment tree.

## API

| Method | Description | Complexity |
|---|---|---|
| `WaveletTree(vector<int> arr, int lo, int hi)` | Build from array with values in `[lo, hi]` | O(n log V) |
| `kth(int l, int r, int k)` | k-th smallest in `arr[l..r]` (1-indexed k, 0-indexed l/r) | O(log V) |
| `count_less(int l, int r, int x)` | Count elements `< x` in `arr[l..r]` | O(log V) |
| `count_range(int l, int r, int x, int y)` | Count elements in `[x, y]` in `arr[l..r]` | O(log V) |

## Notes

- **Indices:** Array positions `l`, `r` are **0-indexed**; `k` in `kth` is **1-indexed**.
- **Value range:** `lo` and `hi` must tightly bound all values in `arr`. Use coordinate compression if values are large/sparse.
- **Memory:** O(n log V) — each level stores n integers total.
- **vs. Persistent Segment Tree:** Wavelet Tree has better cache locality and simpler code for static-array order-statistic queries. Persistent Segment Trees support online updates (persistence) but have higher constant factors.
- **Coordinate compress** values before building if the range V is large:
  ```cpp
  // Example usage
  vector<int> arr = {3, 1, 4, 1, 5, 9, 2, 6};
  WaveletTree wt(arr, 1, 9);
  int ans = wt.kth(0, 4, 2);        // 2nd smallest in arr[0..4]
  int cnt = wt.count_range(1, 5, 3, 6); // count in [3,6] within arr[1..5]
  ```
