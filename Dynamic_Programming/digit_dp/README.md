# Digit DP

**Type:** `DigitDP` · **Complexity:** `O(D · S · 10)` where `D` = number of digits, `S` = number of DP states

## Overview

Counts integers in `[0, R]` or `[L, R]` satisfying a digit-level property by processing digits from most significant to least significant while tracking:
- `pos` — current digit index.
- `tight` — whether the prefix still matches the upper bound `s`.
- `started` — whether a non-zero digit has been placed yet (needed when leading zeros affect the state).
- `state` — problem-specific accumulated state (default example: digit sum equals `target`).

Memoization is stored for `!tight` states so the table can even be reused across multiple queries if the DP rule is invariant to string length (here reset cleanly per `solve_upto` call).

## API

| Member | Effect |
|--------|--------|
| `DigitDP(target)` | Construct solver with parameter `target` (default `0`). |
| `solve_upto(x)` | Count valid integers in `[0, x]` (`x` as `long long` or decimal `string`). |
| `solve_range(l, r)` | Count valid integers in `[l, r]` (`long long` or decimal `string` bounds). |

## Customization

Edit the three lines marked `// customize` inside `dfs`:
- Base case `if (pos == n)`: return `1` if `state` satisfies the condition, else `0`.
- Transition `nstate`: update `state` with digit `d` (e.g. modulo `K`, last digit, bitmask of seen digits).
- Optional pruning and `memo` dimensions to match the new state space.

## Notes

- Supports huge bounds (`R` up to thousands of digits) via `solve_range(const string& l, const string& r)`.
- `solve_upto(-1)` returns `0`, so `solve_range(0LL, r)` includes `0` if `0` satisfies the base case.
- When `started == 0` and `d == 0`, you are still placing leading zeros — use `started` to skip constraints (such as "no adjacent equal digits" or "divisible/product rules") on leading zeros.
