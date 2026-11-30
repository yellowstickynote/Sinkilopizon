# Coordinate Compression

**Type:** `CoordinateCompression<T>` · **Complexity:** build `O(n log n)`, lookup `O(log n)`

## Overview

Maps arbitrary values (such as coordinates up to `10^9` or negative integers) into compact **0-based** integer IDs `[0, k - 1]` while preserving relative order. Useful before indexing into Fenwick trees, segment trees, or frequency arrays.

## Template parameters

- `T` — value type (defaults to `long long`).

## API

| Member | Effect |
|--------|--------|
| `CoordinateCompression()` | Empty compressor; populate with `add()` then call `build()`. |
| `CoordinateCompression(v)` | Construct and immediately sort/deduplicate from `vector<T> v`. |
| `add(x)` | Register a value before calling `build()`. |
| `build()` | Sort and deduplicate all registered values. |
| `get(x)` | 0-based compressed index of `x` (`lower_bound`). |
| `contains(x)` | Returns `true` if `x` exists in the compressed domain. |
| `original(id)` | Recover original value from 0-based compressed ID `id`. |
| `size()` | Number of distinct values `k`. |
| `compress(v)` | Return a `vector<int>` mapping every element of `v` via `get`. |

## Notes

- If you add values incrementally with `add(x)`, call `build()` once before querying `get`, `contains`, `original`, `size`, or `compress`.
- `get(x)` returns the first index with `vals[id] >= x` (`lower_bound`), which also works cleanly for range-query endpoints not present in `vals`.
