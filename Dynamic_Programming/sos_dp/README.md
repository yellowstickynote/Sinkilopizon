# Sum over Subsets DP (SOS DP)

**Type:** Bitmask Zeta/Möbius Transform · **Complexity:** `O(n · 2^n)` time, `O(2^n)` space

## Overview

In-place **Sum over Subsets (SOS)** and **Sum over Supersets** transforms over `n`-bit masks, along with **OR-convolution** and **AND-convolution** via SOS + pointwise multiplication + Möbius inversion.

## API

| Function | Effect |
|----------|--------|
| `sos(f, n)` | In-place subset sum: `f[m] = ∑_{s ⊆ m} orig[s]`. |
| `sos_super(f, n)` | In-place superset sum: `f[m] = ∑_{s ⊇ m} orig[s]`. |
| `or_conv(f, g, n)` | Returns `h` where `h[m] = ∑_{a \| b == m} f[a] · g[b]`. |
| `and_conv(f, g, n)` | Returns `h` where `h[m] = ∑_{a & b == m} f[a] · g[b]`. |

## Notes

- `f` (and `g`) must have size `2^n` (`1 << n`).
- `T` can be any numeric or modular integer type (`long long`, `mint`, etc.) supporting `+=`, `-=`, `*=`.
- To invert `sos` or `sos_super` separately (subset/superset Möbius transform), subtract instead of adding in the inner loop.
- Typically comfortable up to `n ≤ 20` (`2^20 ≈ 10^6`, `n · 2^n ≈ 2 · 10^7`).
