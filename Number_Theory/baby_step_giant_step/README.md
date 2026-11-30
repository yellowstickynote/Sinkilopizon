# Baby-Step Giant-Step (BSGS)

**Type: Number Theory / Discrete Logarithm | Complexity: O(√p) time and space**

## Overview

Solves the **discrete logarithm** problem: given `a`, `b`, `p`, find minimum `x ≥ 0` such that:

```
a^x ≡ b (mod p)
```

- `bsgs`: standard version, requires `gcd(a, p) = 1`.
- `ext_bsgs`: extended version, handles `gcd(a, p) > 1` by peeling off common factors.

## API

| Function | Description |
|---|---|
| `bsgs(a, b, p)` | Solve `a^x ≡ b (mod p)`; assumes `gcd(a,p)=1`; returns min `x≥0` or `-1` |
| `ext_bsgs(a, b, p)` | General solver; handles `gcd(a,p) > 1`; returns min `x≥0` or `-1` |
| `mulmod(a, b, m)` | Overflow-safe `a*b mod m` via `__int128` |
| `powmod(a, b, m)` | Fast modular exponentiation |

## Notes

- **Algorithm**: Split `x = i*k - j` where `k = ⌈√p⌉`. Baby steps store `b * a^j` for `j ∈ [0,k)`. Giant steps iterate `a^(i*k)` looking for a table hit.
- **Space**: `O(√p)` for the hash map.
- **ext_bsgs**: repeatedly divides out `g = gcd(a, p)` until `gcd(a, p/g^t) = 1`, adjusting `b` and tracking an offset. If at any point `g ∤ b`, no solution exists.
- Uses `unordered_map` for O(1) average lookup; worst case O(√p) with bad hash.
- `p` need not be prime for either function.

## Example

```cpp
// Solve 2^x ≡ 3 (mod 1000000007)
long long x = bsgs(2, 3, 1000000007LL);

// Solve 6^x ≡ 1 (mod 12) where gcd(6,12)=6
long long x2 = ext_bsgs(6, 1, 12); // returns 1 (6^1 = 6 ≢ 1 mod 12 → -1 actually)
```
