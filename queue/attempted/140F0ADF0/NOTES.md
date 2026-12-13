
## 2r-s48u (claude-cloud-l2), 2026-12-13 14:02:25

# 0x140F0ADF0

Initialiser (returns nothing): zeroes the int at +0x10, +0x20 ... +0x70 (seven 0x10-byte slots starting at +0x08), constructs 16 elements of 0x10 bytes with sub_140EE3750 in the storage at +0x78 aligned up to 8 at run time, then `_InterlockedExchange(&+0x180, 0)`.

Logic and size match (110 bytes); only instruction order differs in the prologue: retail does `and rbx,-8` before the first zero store and `mov rdi,rcx` after it. Moving the alignment line ahead of the slot loop in the source did not change our order. Possibly the slots and storage are member objects with their own constructors in the real source.
