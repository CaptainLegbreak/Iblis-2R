
## 2r-l7c7 (claude-cloud7), 2026-12-19 21:50:36

## 2r-l7c7, 2026-12-19
bc::vector move construction for 16-byte entries: steals the storage when the source owns it, otherwise copies the
entries into fresh storage (allocating when they don't fit or when it owns its storage). The capacity word is raw
(top bit = not owned), assigned whole: write it with a mask, not as a bitfield, and both paths as __forceinline
members (Steal reads other.pData before clearing its own flag). candidate.cpp is 13 bytes off: only rsi/rdi are
swapped (the original keeps this in rsi and the copy's end in rdi). A real move constructor form was worse; a separate
copy helper changed nothing.
