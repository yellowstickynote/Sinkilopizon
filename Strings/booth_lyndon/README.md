# Booth & Duval (Smallest Rotation / Lyndon Factorization)

**Type:** String / Lyndon Words · **Complexity:** `O(n)` time (`O(1)` extra space for `min_rotation_duval`)

## Overview

Linear-time algorithms for **Lyndon factorization** and **lexicographically smallest cyclic shift**:
- **Booth's algorithm (`min_rotation`):** KMP-failure-style scan over the doubled sequence returning the 0-based starting index of the minimum rotation.
- **Duval's algorithm (`duval`, `duval_ranges`):** splits a sequence into Lyndon words `w_1 ≥ w_2 ≥ … ≥ w_m` (each strictly smaller than all its proper non-empty suffixes) in `O(n)` time.
- **Duval cyclic shift (`min_rotation_duval`):** finds the smallest rotation start index in `O(n)` time and `O(1)` extra space.

Accepts both `string` and `vector<int>` (except `duval`, which returns `vector<string>`).

## API

| Function | Effect |
|----------|--------|
| `min_rotation(s)` | Start index `0..n-1` of the lexicographically smallest cyclic rotation (Booth). |
| `min_rotation_duval(s)` | Same start index in `O(n)` time and `O(1)` extra space (Duval). |
| `duval_ranges(s)` | Closed 0-based `[l, r]` ranges of the unique Lyndon factorization of `s`. |
| `duval(s)` | `vector<string>` of Lyndon factors of `string s`. |

## Notes

- For cyclic strings with equal characters (e.g. `"abab"`), `min_rotation` and `min_rotation_duval` both return the smallest valid 0-based starting index (`0` for `"abab"`).
- To get the rotated string itself: `rotate(s.begin(), s.begin() + idx, s.end())` or `s.substr(idx) + s.substr(0, idx)`.
- For **lexicographically largest** rotation or factorization, negate elements or map `c -> -c`.
