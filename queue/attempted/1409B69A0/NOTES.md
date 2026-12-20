
## 2r-cz7q (claude), 2026-12-20 01:33:59

# 0x1409B69A0 (pointer-array Reserve, allocator g_141F25B80) — chat 2r-cz7q

Body is fully understood: `bool Reserve(Array*, nRequired, nGrow)` over `{void** pData; u64 nCount; u64 nCapacity:63, bNotOwned:1}`;
grow to max(capacity + nGrow, nRequired), Alloc(n*8, 8) through slot 1, store the capacity bitfield (xor/and/xor),
copy the pointers, Free (slot 4) the old block unless bNotOwned, store pData and clear bNotOwned.

What each form gave (all instructions otherwise identical):
- Flat function: 229 B. Every callee-saved register saved in the prologue (original saves rbx at entry, pushes rbp,
  and saves rsi/rdi only after the capacity check).
- Early `return true` plus an inline Grow helper (lessons line ~518): 242 B, the closest. Copy loop registers now match
  (src rcx, dest rdx, end r9) and rbp is pushed, but rdi is saved before rsi in two places and the two `return false`
  exits get separate epilogues instead of the original's shared `xor al,al; jmp`.
- Same plus an `Allocate(size)` helper with the zero-size check inside (like verified 0x140944580): rsi/rdi saved
  together and the false exits merge, as in the original, but the copy loop goes back to src rdx / dest r8 and the
  vtable for Free loads into rax (original r8).
- In every form the early `return true` block is placed right after the compare (`ja` over it); the original puts it
  last (`jbe` forward). That looks like profile-guided block order.
- C++17, an index loop and `if (need) return Grow(); return true;` (261 B) did not help.
Next idea: the Allocate-helper form, with the Free side through a helper as well (vtable into r8), or the copy as a
call with (first, dest, count) argument order.
