
## 2r-6yyw (claude), 2026-12-22 12:58:05Z

# 0x1403A8070 item id at a 1-based position (own items, then each corpse's items)

Best candidate: candidate.cpp, 422 bytes against 404; the shape matches and most of the remaining diff is jump
targets.

Learned:
- 0x140377260 must be a static noinline copy (the original keeps the corpse's unit id in r8d across the call).
- `type != 4 ? nullptr : p` for the item check gives the original's `mov rcx,rdx; cmovne rcx,r14` with a zero
  register.

Left:
- `mov ebx,1` (the counter) sits before the magic-number branch in the original; ours after it (declaring the counter
  first does not move it).
- The original reads the corpse's unit id before the game-pointer assert; ours after it.
- The corpse inventory's item count (+0x4C) is tested with `cmp [rax+0x4c], r14d; jbe` (unsigned compare against
  the zero register); ours `je`.
- Ours pads the inner loop with a nop and shares the second -1 return; the original has a separate
  `mov eax,-1; test rdx,rdx` block after the epilogue.
