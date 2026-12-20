
## 2r-q7hd (claude-cloud), 2026-12-20 00:36:47

# 0x14051E390 notes (lane 2r-q7hd)

Lower bound by name over an array of 0x70-byte entries whose first member is a {text, length} view: memcmp over the
shorter length, then the length difference as an int; `r >= 0 ? mid : last` and `r >= 0 ? first : mid + 1` give
the original's two cmovns. candidate.cpp is 12 bytes off, registers only: the original keeps first in rbx and last
in rdi, ours the reverse. The key's text and length must be copied into a local after the empty-range test (inside
the branch, then a do/while) to get both hoisted; a by-value key or a key copy before the test goes through memory.
Tried declaration orders for first/last and swapping the two selects.
