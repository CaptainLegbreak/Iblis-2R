
## 2r-8hpw (claude), 2026-12-19 22:28:37

# 0x1404ABB60: name to lower-case underscore form

Logic is right in every variant: strlen, drop trailing ' ' and ')', then for each character push tolower(c); if it
isn't a letter or digit, pop it and push '_' unless it was an apostrophe; otherwise push '_' before a following
capital, or between a non-digit and a following digit. Pushes go through 0x14005CEA0 (grow) as an inline PushBack.

What differs: the original loads the size at the top of each iteration into r12, keeps r12 + 1 in r15 for the grow
argument, the terminator index and the new size, and the pop writes the terminator at r12 and stores r12.
- PushBack as `n = size; grow(n + 1); data[size] = c; data[n + 1] = 0; size = n + 1` with PopBack `size - 1`
  (best.cpp, 381 vs 375 bytes): registers differ (old size in rsi, string in r12) and the pop computes r15 - 1.
- Capturing the size before the push and truncating to it makes the compiler carry the size across iterations
  instead of reloading it (389-395 bytes).
- PushBack `n = size + 1` with PopBack `size - 1`: 341 bytes, pop and the second '_' push merged.
Next idea: a push helper that appends a buffer (pointer, count) or a resize(n) helper for the pop.
