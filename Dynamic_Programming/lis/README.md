# Longest Increasing Subsequence (LIS)

**Type:** Patience Sorting / Binary Search · **Complexity:** `O(n log n)` time, `O(n)` space

## Overview

Computes the **Longest Increasing Subsequence** in `O(n log n)` using `tails` + binary search (`lower_bound` for strictly increasing `<`, `upper_bound` for non-decreasing `<=`). Supports both computing the length and reconstructing the actual 0-based indices or element values.

## API

| Function | Effect |
|----------|--------|
| `lis_length(a, strict = true)` | Length of the LIS of `a` (`<` if `strict`, `<=` otherwise). |
| `lis_indices(a, strict = true)` | 0-based indices of an optimal LIS in increasing order. |
| `lis_sequence(a, strict = true)` | Elements of an optimal LIS. |

## Notes

- Set `strict = false` for **Longest Non-Decreasing Subsequence (LNDS)**.
- For Longest Decreasing / Non-Increasing Subsequence, reverse `a` or negate numeric values before calling.
- Safely returns `0` / `{}` when `a` is empty.
