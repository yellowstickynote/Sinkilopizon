# Prefix Trie

**Type:** `Trie` · **Complexity:** insert / query / erase `O(|s|)`, space `O(Σ · total_nodes)`

## Overview

Vector-backed **prefix tree (trie)** supporting insertions, deletions, exact word counts, and prefix frequency queries over `string` or `vector<int>` keys. Each node stores `pass` (number of inserted words sharing this prefix) and `end` (number of inserted words ending exactly here).

## API

| Member | Effect |
|--------|--------|
| `Trie(sigma = 26, norm = 'a')` | Empty trie over `[norm, norm + sigma)` (default `'a'..'z'`). |
| `insert(s)` | Insert one copy of sequence `s`. |
| `erase(s)` | Remove one copy of `s` if present; returns `true` if removed. |
| `count_exact(s)` | Number of inserted copies of `s`. |
| `count_prefix(p)` | Number of inserted words that have `p` as a prefix. |
| `contains(s)` | Returns `true` if `s` is currently in the trie. |
| `starts_with(p)` | Returns `true` if at least one word starts with `p`. |

## Notes

- Uses contiguous `vector<Node>` storage (no manual `new`/`delete`).
- For digit strings (`'0'..'9'`), construct as `Trie(10, '0')`.
- Symbols must lie in `[norm, norm + sigma)`. For binary XOR queries over integers, use `Xortrie` in `Data_Structures/xor_trie`.
