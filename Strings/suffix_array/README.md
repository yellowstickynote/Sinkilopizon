# Suffix Array

**Type:** String · **Complexity:** O(n log n) build, O(n) LCP (Kasai), O(n log n) query

## Overview

A **suffix array** `sa` is a sorted array of all suffixes of a string. Combined with the **LCP array** (built via Kasai's algorithm), it enables powerful string queries:
- Counting / enumerating distinct substrings
- Finding the lexicographically k-th distinct substring
- Longest common substring between two strings
- Pattern matching in O(m log n)

The build uses prefix-doubling (O(n log n)). `lcp[i]` = length of the longest common prefix between `sa[i]` and `sa[i-1]`.

## API

| Method | Description |
|--------|-------------|
| `SuffixArray(const string& s)` | Build SA + LCP for string `s` |
| `sa[i]` | Start index of the i-th lexicographically smallest suffix |
| `rank_[i]` | Position of suffix starting at `i` in the sorted order |
| `lcp[i]` | LCP between suffix `sa[i]` and `sa[i-1]` (lcp[0] = 0) |
| `count_distinct_substrings()` | Returns total number of distinct substrings |
| `kth_substring(k)` | Returns k-th distinct substring (1-indexed, lexicographic) |
| `longest_common_substring(t)` | Returns LCS between construction string and `t` |

## Notes

- The string must be non-empty. The separator `'#'` used in `longest_common_substring` must not appear in either string.
- `kth_substring` runs in O(n); if you need it fast for many queries, precompute prefix sums of `(n - sa[i]) - lcp[i]`.
- For O(n) suffix array construction, replace the sort with a radix sort or use the SA-IS algorithm.
- LCP range minimum queries (sparse table) unlock O(1) LCP between any two suffixes.
