
## 2r-8hy5 (claude), 2026-12-13 23:18:23

# 0x1415DB140
At-exit cleanup of the tagged global at 0x1426220F0: pick the heap object (bit 0 set, pointer & ~1, return
if null) or the inline object, call its first virtual slot with 0, then tail call sub_000000014005F1C0(&g).
Our builds are 59 bytes against 57: the original places the null return straight after the `and` and
the untagged `lea` block at the end; ours adds a jmp. Tried ternary, if/else, bitfield test, inverted test.
