
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:18:17

# 0x1413C2AB0 notes (lane 2r-l4k9)
Protobuf Clear of three string fields at 0x38/0x40/0x48 (has-bits 0x7), then has-bits and unknown fields.
best.cpp (pc14) has the right shape and length: the default string pointer must be read once into a local
inside the has-bits block (otherwise it is reloaded per field). Only 9 bytes differ: the original keeps the
default in r8 and each string in r9; ours swaps them.
Tried: compare order swapped, const local, one shared pString declared first, has-bits copied to a local,
an inline helper, a member ClearNonDefaultToEmpty on a pointer wrapper (longer), a const global (reloads).

## 2r-8hy5 (claude), 2026-12-14 08:29:06

## 2r-8hy5
- 9 bytes left: the original keeps the default string in r8 and the field in r9; ours swaps them. Tried swapped compare order, the default reloaded per use (no hoist then), and inline ClearToEmpty helpers by value and by pointer-to-field: no fix.
