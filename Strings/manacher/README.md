# Manacher's Algorithm

**Type:** `Manacher` · **Complexity:** `O(n)` build, `O(1)` substring palindrome check, `O(n)` longest palindrome

## Overview

Computes the maximal palindrome radius centered at every index of a string in linear time:
- `p[i]` — radius for **odd-length** palindromes centered at `i`: longest `r ≥ 0` such that `s[i - r .. i + r]` is a palindrome (length `2·p[i] + 1`).
- `q[i]` — radius for **even-length** palindromes centered between `i - 1` and `i`: longest `r ≥ 0` such that `s[i - r .. i - 1]` mirrors `s[i .. i + r - 1]` (length `2·q[i]`).

## API

| Member | Effect |
|--------|--------|
| `Manacher(s)` | Build `p` and `q` arrays for `string s` in `O(n)`. |
| `p[i]` | Odd palindrome radius at center `i`. |
| `q[i]` | Even palindrome radius between `i - 1` and `i` (`q[0] = 0`). |
| `is_palindrome(l, r)` | Returns `true` iff closed substring `s[l..r]` (0-based) is a palindrome. |
| `longest()` | Returns `{start, length}` of a longest palindromic substring (`{0, 0}` if empty). |

## Notes

- Total number of palindromic substrings in `s` is `∑_i (p[i] + 1 + q[i])`.
- All indices are 0-based; `is_palindrome(l, r)` treats `l > r` as `true`.
