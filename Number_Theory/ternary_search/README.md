# Ternary Search

**Type: Search / Optimization | Complexity: O(log((hi-lo)/ε)) iterations**

## Overview

Finds the minimum (or maximum) of a **unimodal** function:
- **Integer domain**: repeatedly narrows `[lo, hi]` by thirds until ≤ 2 candidates remain.
- **Real domain**: runs a fixed number of iterations; 200 iterations gives ~10⁻³⁰ relative precision.

## API

| Function | Description |
|---|---|
| `ternary_search_min(lo, hi, f)` | Integer minimum of unimodal (convex) `f` on `[lo, hi]` |
| `ternary_search_max(lo, hi, f)` | Integer maximum of unimodal (concave) `f` on `[lo, hi]` |
| `ternary_search_real(lo, hi, f, iters)` | Real minimum of unimodal `f` on `[lo, hi]`; default 200 iters |
| `ternary_search_real_max(lo, hi, f, iters)` | Real maximum of unimodal `f` on `[lo, hi]` |

## Notes

- **Unimodal requirement**: the function must have exactly one local extremum. For minimum: strictly decreasing then strictly increasing (convex valley).
- **Integer ternary search** terminates when `hi - lo ≤ 2`, then checks the ≤3 remaining candidates by brute force.
- **Real ternary search**: each iteration reduces the interval by `1/3`. After `k` iterations, interval size is `(2/3)^k * (hi-lo)`. 200 iterations ≈ `(2/3)^200 ≈ 10⁻³⁵`.
- **Nested ternary search** (2D): to minimize `f(x, y)` where for each `x`, `g(x) = min_y f(x,y)` is unimodal in `x`, apply ternary search on `x` with inner ternary search on `y` per evaluation: O(log²(range)) queries.
- **Pitfalls**: integer ternary search can fail on flat regions or when `f(m1) == f(m2)`. For discrete functions with large flat regions, use binary search on the derivative instead.

## Example

```cpp
// Minimum of (x-7)^2 on integers [0, 20]
auto res = ternary_search_min(0LL, 20LL, [](long long x){ return (x-7)*(x-7); });
// res == 7

// Minimum of a real function
double x = ternary_search_real(0.0, 10.0, [](double t){ return (t-3.5)*(t-3.5) + 1; });
// x ≈ 3.5

// 2D: minimize f(x, y) = (x-3)^2 + (y-5)^2
auto best_x = ternary_search_real(0.0, 10.0, [](double x) {
    return ternary_search_real(0.0, 10.0, [x](double y) {
        return (x-3)*(x-3) + (y-5)*(y-5);
    });
});
```
