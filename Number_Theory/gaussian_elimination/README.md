# Gaussian Elimination

**Type: Linear Algebra | Complexity: O(n³) over ℝ, O(n²·w/64) over GF(2)**

## Overview

Two variants:

1. **`gauss`** — floating-point Gaussian elimination with partial pivoting. Solves `Ax = b` for real-valued systems. Returns the unique solution, or empty vector if the system has no unique solution (inconsistent or underdetermined).

2. **`GaussGF2`** — Gaussian elimination over GF(2) (the field with two elements, 0 and 1). Solves XOR linear systems. Each equation is a bitmask where bit `i` is the coefficient of `x_i` and bit `n` is the RHS constant.

## API

### Real-valued (`gauss`)

| Function | Description |
|---|---|
| `gauss(a)` | Solve `n×n` system; `a` is `n×(n+1)` augmented matrix `[A\|b]`; returns `x` or `{}` |

### GF(2) (`GaussGF2`)

| Method | Description |
|---|---|
| `GaussGF2(n)` | Initialize for `n` variables |
| `add(mask)` | Insert equation (bitmask); returns `true` if linearly independent |
| `rank()` | Returns rank of the system |
| `solve(eqs, assignment)` | Solve full system; free variables set to 0; returns `false` if inconsistent |

## Notes

- **Partial pivoting** in `gauss` improves numerical stability; uses `EPS = 1e-9` for zero detection.
- **GF(2) basis** is stored in row-echelon form; `basis[i]` holds the pivot row for bit `i`.
- For XOR equations, bit `n` (i.e., `1LL << n`) encodes the RHS value (0 or 1).
- `solve()` in `GaussGF2` is a convenience wrapper; for incremental insertion use `add()` directly.
- For rank computation alone: insert all equations and call `rank()`.
- Over GF(2), if `add(mask)` returns `false` and bit `n` of `mask` is `1`, the system is inconsistent.

## Example

```cpp
// Real: solve x+y=3, 2x-y=0
vector<vector<double>> A = {{1,1,3},{2,-1,0}};
auto sol = gauss(A); // sol = {1, 2}

// GF(2): x0 XOR x1 = 1, x1 XOR x2 = 0
GaussGF2 g(3);
g.add(0b011 | (1LL << 3)); // x0^x1=1
g.add(0b110 | (0LL << 3)); // x1^x2=0
vector<long long> eqs = {0b011|(1LL<<3), 0b110};
vector<int> asgn;
g.solve(eqs, asgn);
```
