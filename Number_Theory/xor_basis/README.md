# XOR Linear Basis

**Type: Linear Algebra over GF(2) | Complexity: O(BITS) per operation**

## Overview

Maintains a **linear basis** for a set of integers under XOR. Conceptually, it stores a maximal linearly independent subset (over GF(2)) of the inserted values, spanning the same set of XOR combinations.

Supports maximum XOR, minimum XOR, k-th smallest XOR value, membership testing, and merging two bases.

## API

| Method | Description |
|---|---|
| `XorBasis()` | Initialize empty basis |
| `insert(x)` | Insert `x`; returns `true` if `x` is independent of current basis |
| `max_xor()` | Maximum XOR achievable as XOR of some subset of inserted elements |
| `min_xor()` | Minimum non-zero XOR; returns `0` if zero is representable |
| `can_represent(x)` | Returns `true` if `x` is in the span of the basis |
| `kth(k)` | `k`-th smallest XOR value (0-indexed); returns `-1` if out of range |
| `merge(other)` | Returns a new `XorBasis` spanning both bases |

## Notes

- `BITS = 60` by default; change to `64` for `unsigned long long` or `30` for small integers.
- `has_zero = true` after any insertion that reduces to `0` (dependent element); this means 0 is a valid subset XOR.
- **`kth`** internally builds a reduced row echelon form; it treats the span as a vector space of size `2^rank` with or without 0 depending on `has_zero`.
- **Merging**: insert all elements of `other` into a copy of `this`; O(BITS²) time.
- For **online maximum XOR of a fixed set XOR'd with queries**, insert all set elements, then for each query call `max_xor()` after seeding `res` with the query value.

## Example

```cpp
XorBasis xb;
xb.insert(6);  // 110
xb.insert(3);  // 011
xb.insert(5);  // 101
long long mx = xb.max_xor();       // 7 (= 6^3^5 ^ something)
bool ok = xb.can_represent(5);     // true
long long third = xb.kth(2);       // 3rd smallest XOR value
```
