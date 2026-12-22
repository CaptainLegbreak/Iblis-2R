
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:24:29Z

# 0x14018A2F0 (fill the panel slot holding an id with the id's name)

candidate.cpp has the logic (search of the 16 ids at +0x168, key {id, true}, name string from 0x1400A0720 with the
empty-name length check, 0x14018A3E0 with the 0x28-byte slot at +0x1B0, string dtor testing the owned bit).
~19 bytes differ from register choice in the search loop: the image walks the ids with rcx (this + 0x168, `this`
moved to rsi first) and counts in rax; ours swaps them, whatever the order of the loop variables. Register-only.
