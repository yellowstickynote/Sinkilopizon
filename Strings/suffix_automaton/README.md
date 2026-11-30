# Suffix Automaton (SAM)

**Type:** String · **Complexity:** O(n) build, O(n) distinct substrings / occurrence counting

## Overview

The **Suffix Automaton** is the smallest DFA that accepts all suffixes of a string. It has at most `2n - 1` states and `3n - 4` transitions, making it one of the most powerful online string structures.

Key properties:
- Every path from the initial state spells out a **substring** of `s`
- States correspond to **endpos equivalence classes** — sets of positions where a substring ends
- The **suffix link tree** is the key to propagating counts

## API

| Method / Field | Description |
|----------------|-------------|
| `SuffixAutomaton()` | Initialize with a single initial state |
| `extend(char c)` | Append character `c` to the automaton (online) |
| `size()` | Number of states in the automaton |
| `st[v].len` | Length of the longest string in state `v` |
| `st[v].link` | Suffix link (parent in the suffix link tree) |
| `st[v].next[c]` | Transition on character `c` |
| `count_distinct_substrings()` | Total distinct non-empty substrings |
| `count_occurrences()` | Per-state occurrence count after propagation |

## Notes

- Each state `v` represents strings of lengths `(st[st[v].link].len, st[v].len]`.
- For **occurrence counting**, call `count_occurrences()` after extending with the string — each `extend()` marks `occ[last]++` automatically, and `count_occurrences()` propagates counts up the suffix link tree.
- The SAM doubles as a **DAG of substrings**: the number of paths from state 0 equals the number of distinct substrings.
- For **multiple strings**, build separate SAMs or use the generalized SAM (reset `last = 0` between strings).
- Memory: `O(n)` states; each state holds 26 children — consider using `map<char,int>` for large alphabets.
