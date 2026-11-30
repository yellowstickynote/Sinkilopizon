# Lucas' Theorem and Combinatorics

**Type: Number Theory / Combinatorics | Complexity: O(log_p(n)) for Lucas; O(n) precomputation, O(1) per query for Combinatorics**

## Overview

Two tools for computing **binomial coefficients** modulo a prime:

1. **`lucas(n, k, p)`** — Lucas' theorem for large `n` with small prime `p`. Decomposes `C(n,k) mod p` by writing `n` and `k` in base `p`.

2. **`Combinatorics`** — Precomputed factorial table for a fixed large prime `MOD` (default `1e9+7`). O(1) per query for `C(n,k)`, `P(n,k)`, and Catalan numbers.

## API

| Function/Method | Description |
|---|---|
| `lucas(n, k, p)` | `C(n,k) mod p`; `p` must be prime; works for `n` up to any size |
| `Combinatorics(n, mod)` | Precompute factorials up to `n` modulo `mod` (must be prime) |
| `C(n, k)` | Binomial coefficient `C(n,k) mod MOD`; returns 0 if `k<0` or `k>n` |
| `P(n, k)` | Permutation `n!/(n-k)! mod MOD` |
| `catalan(n)` | Catalan number `C(2n,n)/(n+1) mod MOD` |

## Notes

- **Lucas' theorem**: `C(n,k) ≡ ∏ C(nᵢ, kᵢ) (mod p)` where `nᵢ`, `kᵢ` are base-`p` digits. Returns 0 when any `kᵢ > nᵢ` (Kummer's theorem).
- **Combinatorics** uses Fermat's little theorem to compute `inv_fact[n] = fact[n]^(MOD-2)` and fills the rest via `inv_fact[i] = inv_fact[i+1] * (i+1)`.
- For `n > MAXN`, use Lucas or Andrew Granville's generalization (Granville's extension).
- **Catalan numbers**: `C_0=1, C_1=1, C_2=2, C_3=5, C_4=14, ...`; count many combinatorial objects (BSTs, valid bracket sequences, polygon triangulations).
- For **Vandermonde's identity**: `C(m+n, r) = Σ C(m,k)*C(n,r-k)`.

## Example

```cpp
// Large n, small prime p
long long c = lucas(1000000000LL, 500000000LL, 7); // C(1e9, 5e8) mod 7

// Fast queries with precomputed table
Combinatorics comb(2000000);
long long c2 = comb.C(1000000, 400000);  // C(1e6, 4e5) mod 1e9+7
long long cat = comb.catalan(10);        // 14th Catalan = 16796... mod 1e9+7
```
