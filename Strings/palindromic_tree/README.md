# Palindromic Tree (Eertree)

**Type:** `PalindromicTree` · **Complexity:** `O(n)` amortized time (`O(n · Σ)` space)

## Overview

Online **Eertree (Palindromic Tree)** maintaining every **distinct palindromic substring** as a node in two rooted trees (`node 0` of length `-1` for odd palindromes, `node 1` of length `0` for even palindromes) linked by longest proper palindromic suffixes (`link`). Real palindromes occupy indices `2 .. nodes.size() - 1`. Supports `string` or `vector<int>` sequences over `[norm, norm + sigma)`.

## API

| Member | Effect |
|--------|--------|
| `PalindromicTree(sigma = 26, norm = 'a')` | Empty eertree (`'a'..'z'` by default). |
| `PalindromicTree(s, sigma = 26, norm = 'a')` | Build directly from `string` or `vector<int>` `s`. |
| `extend(c)` | Append one character/symbol; returns node ID of longest palindromic suffix. |
| `distinct_count()` | Number of distinct non-empty palindromic substrings (`nodes.size() - 2`). |
| `total_count()` | Total number of palindromic substrings (with multiplicity). |
| `max_len()` | Length of the longest palindromic substring (`0` if empty). |
| `count_occurrences()` | Propagates `occ` up suffix links; `res[v]` = occurrences of node `v`'s palindrome. |
| `nodes[v].len`, `link`, `depth` | Palindrome length, suffix-link parent, and count of palindromic suffixes ending at `v`. |

## Notes

- Every appended character introduces at most **one** new distinct palindrome, so `nodes.size() ≤ |s| + 2`.
- Symbols must lie in `[norm, norm + sigma)` (since `text[0] = -1` acts as a sentinel).
- `nodes[v].depth` gives the number of palindromic suffixes of any position whose longest palindromic suffix is `v`.
