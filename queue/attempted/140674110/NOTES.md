
## 2r-6yyw (claude), 2026-12-22 10:01:24Z

# 0x140674110 (list cursor: move to the next selectable entry)

candidate.cpp is 5 bytes off, all in stack-slot choice: the original puts the cell argument in the rcx home slot
(rsp+0x40), the two GetSize() return temporaries at 0x48/0x50 and saves rbx at rsp+0x20 (r9 home); ours shares
the first GetSize temporary with the cell at 0x40 and saves rbx at 0x18.

What got it there:
- The two cell-taking virtuals (slots 17 and 19) are called through a loaded function pointer, with the cell's
  index stored before the load and its row after (gives the original's `mov r8, [rax+0x88]; ... call r8`).
- GetSize() is called before nIndex is read; the UI pointer is loaded once after the work, with a bSelected flag
  (gives the jmp into the shared null/pending test).
- 0x140823E40 returns int here (registry says void): declared with a differs line.

Tried for the slots: naming the first GetSize result (fixes the slots but then reads it from the stack instead of
through rax, 20 bytes), binding it to a const reference (same), declaring the cell first and filling it by reference.
