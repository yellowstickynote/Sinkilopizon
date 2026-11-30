# Ordered Set & Ordered Multiset (GNU PBDS)

**Type:** `ordered_set<T, Comp>`, `ordered_map<K, V, Comp>`, `OrderedMultiset<T>` · **Complexity:** `O(log n)` per operation

## Overview

Policy-based red-black tree (`__gnu_pbds::tree`) supporting standard `std::set` / `std::map` operations **plus** order statistics:
- `find_by_order(k)`: iterator / value of the `k`-th smallest element (**0-indexed**).
- `order_of_key(x)`: number of elements strictly smaller than `x`.

`OrderedMultiset<T>` wraps `ordered_set<pair<T, int>>` with a unique monotonic ID so duplicates work safely without the `less_equal` PBDS quirks.

## API

### `ordered_set<T, Comp>` / `ordered_map<K, V, Comp>`

| Member | Effect |
|--------|--------|
| `insert(x)` / `erase(x)` | Insert or remove element `x`. |
| `find_by_order(k)` | Iterator to the `k`-th element (0-indexed; `end()` if `k >= size()`). |
| `order_of_key(x)` | Number of elements strictly before `x` under `Comp`. |

### `OrderedMultiset<T>`

| Member | Effect |
|--------|--------|
| `insert(x)` | Insert one copy of `x`. |
| `erase_one(x)` | Erase a single copy of `x` if present; returns `true` if erased. |
| `order_of_key(x)` | Count of elements strictly `< x`. |
| `count(x)` | Number of copies of `x` currently stored. |
| `contains(x)` | Returns `true` if at least one copy of `x` exists. |
| `find_by_order(k)` | `const T&` of the `k`-th smallest element (0-indexed). |
| `size()` / `empty()` / `clear()` | Container size and reset. |

## Notes

- Requires GCC (`g++`) with `<ext/pb_ds/assoc_container.hpp>` and `<ext/pb_ds/tree_policy.hpp>` (not included in `<bits/stdc++.h>`).
- If using `#define int long long` (as in `head.cpp`), place the `#include <ext/pb_ds/...>` headers **above** `#define int long long` to avoid macro collisions inside GCC's internal headers.
- Prefer `OrderedMultiset<T>` over `ordered_set<T, less_equal<T>>`, since `less_equal` breaks `find()` and swaps `lower_bound` / `upper_bound`.
