# Harmonic Sum / Floor Sum

**Type: Number Theory | Complexity: O(√N) for harmonic_sum; O(log(max(a,m))) for floor_sum**

## Overview

Three related utilities for summing floor-division expressions:

1. **`harmonic_sum(N)`** — Computes `Σᵢ₌₁ᴺ ⌊N/i⌋` in O(√N) using the block (divisor) trick.
2. **`harmonic_sum(N, l, r)`** — Same sum restricted to `i ∈ [l, r]`.
3. **`floor_sum(n, m, a, b)`** — Computes `Σᵢ₌₀ⁿ⁻¹ ⌊(a·i + b) / m⌋` via an Euclidean-algorithm–style recursion (AtCoder Library style), O(log(max(a,m))).

## API

| Function | Description |
|---|---|
| `harmonic_sum(N)` | `Σᵢ₌₁ᴺ ⌊N/i⌋`; O(√N) |
| `harmonic_sum(N, l, r)` | `Σᵢ₌ₗʳ ⌊N/i⌋`; O(√N) |
| `floor_sum(n, m, a, b)` | `Σᵢ₌₀ⁿ⁻¹ ⌊(aᵢ+b)/m⌋`; O(log(max(a,m))); all args non-negative |

## Notes

- **Block trick**: For `harmonic_sum`, each distinct value `q = ⌊N/i⌋` covers a contiguous block `i ∈ [⌊N/(q+1)⌋+1, ⌊N/q⌋]`. There are O(√N) distinct values.
- **floor_sum** implements the standard lattice-point identity: the number of lattice points `(x,y)` with `0≤x<n`, `0<y≤(ax+b)/m` equals the sum. The recursion mirrors the Euclidean algorithm.
- `Σᵢ₌₁ᴺ ⌊N/i⌋` counts the number of pairs `(a,b)` with `1≤a≤N`, `1≤b≤N`, `a|b` (i.e., the total number of divisors of `1..N`). It is asymptotically `N ln N + (2γ-1)N + O(√N)`.
- **Connection to multiplicative functions**: `Σᵢ₌₁ᴺ f(i) = Σᵢ₌₁ᴺ ⌊N/i⌋ g(i)` when `f = g * 1` (Dirichlet convolution), enabling O(√N) evaluation for many multiplicative sums.
- For `floor_sum`, all parameters must be non-negative. For signed inputs, adjust `a` and `b` modulo `m` beforehand.

## Example

```cpp
// Sum of floor(10/i) for i=1..10 = 10+5+3+2+2+1+1+1+1+1 = 27
long long s = harmonic_sum(10); // 27

// Partial sum: floor(10/i) for i=3..7
long long s2 = harmonic_sum(10, 3, 7); // 3+2+2+1+1 = 9

// Sum of floor((3i + 2) / 5) for i=0..4
// = 0+1+1+2+2 = 6? (check: (0+2)/5=0, (3+2)/5=1, (6+2)/5=1, (9+2)/5=2, (12+2)/5=2)
long long fs = floor_sum(5, 5, 3, 2); // 6
```
