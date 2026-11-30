# Chinese Remainder Theorem (CRT)

**Type: Number Theory | Complexity: O(log(min(m1, m2))) per merge**

## Overview

Solves systems of simultaneous congruences of the form:

```
x ≡ r1 (mod m1)
x ≡ r2 (mod m2)
...
```

Supports both **coprime** moduli (classic CRT) and **non-coprime** moduli (general CRT). Uses Extended Euclidean algorithm internally.

## API

| Function | Description |
|---|---|
| `crt(r1, m1, r2, m2)` | Merge two congruences; returns `{r, m}` with `x ≡ r (mod m)`, or `{0, -1}` if no solution |
| `crt(congruences)` | Merge a vector of `{remainder, modulus}` pairs left-to-right |
| `ext_gcd(a, b, x, y)` | Extended Euclidean; sets `ax + by = gcd(a,b)`; returns `{gcd, 0}` |

## Notes

- **Coprime moduli**: a unique solution always exists mod `lcm(m1, m2) = m1*m2`.
- **Non-coprime moduli**: a solution exists iff `gcd(m1, m2) | (r2 - r1)`. The solution is unique mod `lcm(m1, m2)`.
- Uses `__int128` to avoid overflow during intermediate multiplication.
- For modular inverse: when `gcd(a, m) = 1`, use `ext_gcd` to get `x` s.t. `ax ≡ 1 (mod m)`.
- To count solutions in a range `[lo, hi]`: solution is `r + k*m`; count = `floor((hi - r) / m) - floor((lo - 1 - r) / m)`.

## Example

```cpp
// x ≡ 2 (mod 3), x ≡ 3 (mod 5) → x ≡ 8 (mod 15)
auto [r, m] = crt(2, 3, 3, 5); // r=8, m=15

// Multiple congruences
auto [r2, m2] = crt({{2,3},{3,5},{2,7}}); // x ≡ 23 (mod 105)
```
