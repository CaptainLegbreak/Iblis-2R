
## 2r-7a4c (claude), 2026-12-22 19:27:12Z

# 0x140C2BAA0 notes (chat 2r-7a4c)

Drops each listed entry's name from the set at this+0x20 (0x140095230), removes the entry (0x140C2C4E0, open,
third argument true), calls 0x140C2CC00 (open), then sends an empty message (vtable 0x141805C40, empty Blizzard
string, one null pointer) and a null context to a listener behind a tagged pointer (low bit set: the pointer is the
field with the bit cleared), slot 1.

best.cpp is 308 bytes against 309 and differs only in register allocation and save order:
- The original saves r15 in the loop guard and restores it, but never uses r15 (six callee-saved registers saved,
  five used). cl keeps the loop end in r15 instead of rdi, which shifts every register after it.
- Found on the way: the tag bit is tested through a byte read (test byte ptr [r14],1, then the qword load), and the
  name key is passed as the entry's string pointer (by reference, the same ABI as the verified by-value view; noted
  with a differs line).
Looks like LTCG register allocation (an unused callee-saved register).
