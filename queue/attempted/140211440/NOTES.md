
## 2r-l37k (claude), 2026-12-24 03:55:22Z

# 0x140211440 notes (2r-l37k, 2026-12-24)

Frees a DRLG level's build data (listeners from 0x140244490+0x28 first, room flags kept in a new int[nRooms] when bKeep,
rooms, room data nodes, maze/preset/outdoor info by type, then the reset). candidate.cpp is the same code except ONE
register: the room-flags allocation loads the allocator's vtable into r9 (`mov r9,[allocator]; call [r9+8]`), the
original into rax. Everything else is byte-equal, including the frame.

What got it there:
- `ParamHold<int> tKeep(bKeep);` (contrib/permute/paramhold.py idea) moves the saves into the home slots (rbx at r9 home,
  r14 at r8 home, rbp at rcx home) and gives the 0x70 frame.
- The tail reset is one inline memset of 0x4C bytes (`offsetof(n48) + 4`), which gives xorps/movups and `xor eax,eax`.
- `D2_DELETE(reinterpret_cast<void* const&>(...))` so the pointer is read again after the heap init.
- The room loop as `long long i`, `pRoomFlags[i++]` (`[rdi+rdx]`), and the lists walked with a current/next pair.

Tried for the r9: the alloc written as in 0x1401F7420 (D2AllocatorStrc), size forms, nRooms as long long/size_t/const&,
a helper template, branch order, ParamHold on the other parameters, noalias on 0x14075F1C0 (worse).
