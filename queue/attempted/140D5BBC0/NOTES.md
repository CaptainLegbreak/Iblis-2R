
## 2r-gg31 (claude), 2026-12-12 23:22:15

# 0x140D5BBC0

Second argument is a pointer to a holder pointer. Returns false when the holder is null, its list at +8 is null or
has a zero count at +8, or the target at +0x10 (or the target's first field) is null; otherwise sets the byte at
+0xA0 of the target and returns true.

The original computes the "list is empty" result into a byte with sete (1 when the list is null), tests that byte,
then reloads *pp before reading +0x10. Every form here branches directly on the count and keeps the holder in rax.

Tried: || inline member, ternary bool member, a bool local, a count helper compared with zero.
