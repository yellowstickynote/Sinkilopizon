# Möbius Function and Euler's Totient

**Type: Number Theory | Complexity: O(N) sieve, O(min(N,M)) for pair counting**

## Overview

Provides:
- **`mobius_sieve(N)`**: Möbius function `μ(n)` for all `n ≤ N` via linear sieve.
- **`phi_sieve(N)`**: Euler's totient `φ(n)` for all `n ≤ N`.
- **`count_coprime_pairs`**: Count pairs `(a,b)` with `1≤a≤N`, `1≤b≤M`, `gcd(a,b)=1` using Möbius inversion.

## API

| Function | Description |
|---|---|
| `mobius_sieve(N)` | Returns `mu[0..N]`; `mu[0]=0`, `mu[1]=1` |
| `phi_sieve(N)` | Returns `phi[0..N]`; `phi[1]=1`, `phi[p]=p-1` for prime `p` |
| `count_coprime_pairs(N, M, mu)` | Count pairs `(a,b)` with `gcd(a,b)=1`; `mu` must be computed up to `min(N,M)` |
| `count_pairs_gcd(N, M, g, mu)` | Count pairs with `gcd(a,b)=g`; wraps `count_coprime_pairs(N/g, M/g, mu)` |

## Notes

- **Möbius function** values: `μ(1)=1`; `μ(p₁p₂…pₖ)=(-1)^k` for distinct primes; `μ(n)=0` if `p² | n`.
- **Möbius inversion**: if `f(n) = Σ_{d|n} g(d)`, then `g(n) = Σ_{d|n} μ(d) f(n/d)`.
- **Coprime pair counting**: `Σ_{d=1}^{min(N,M)} μ(d) ⌊N/d⌋ ⌊M/d⌋`. Can be accelerated to `O(√N)` using the block trick.
- **Euler's totient**: `φ(n) = n ∏_{p|n} (1 - 1/p)`. Sum formula: `Σ_{d|n} φ(d) = n`.
- The `phi_sieve` uses the multiplicative property: for each prime `p`, divide `phi[j]` by `p` for all multiples.
- **Dirichlet series**: `Σ μ(n)/n^s = 1/ζ(s)` and `Σ φ(n)/n^s = ζ(s-1)/ζ(s)`.

## Example

```cpp
auto mu = mobius_sieve(1000000);
auto phi = phi_sieve(1000000);

// Count coprime pairs (a,b) with 1<=a<=100, 1<=b<=200
long long cnt = count_coprime_pairs(100, 200, mu);

// Count pairs with gcd = 6
long long cnt6 = count_pairs_gcd(600, 1200, 6, mu);

// Möbius inversion: sum of mu over all d|n for n=12
// μ(1)+μ(2)+μ(3)+μ(4)+μ(6)+μ(12) = 1-1-1+0+1+0 = 0 (= [n==1])
```
