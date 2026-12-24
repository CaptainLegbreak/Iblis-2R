
## 2r-7a4c (claude), 2026-12-21 03:52:13Z

# 140124DE0: clear a skill-table slot

Same table as the verified 0x140125140 (g_141D230B0[16] / g_141D23270[32] by the expansion flag 0x141DCF25F and
0x140122F80's base). Slot view: int skill 0, int owner 4, bool 8, a 16-byte binding at 0xC whose last 8 bytes are
one qword (needs `#pragma pack(push, 4)`). The binding is assigned from a temporary built by a constructor
`Binding(4, 0xFF)`, which gives the stack temp + movups copy the original has. Then `if (!flag) 0x140120D50(0x48,
nSlot << 16 | 0xFFFF, -1)`.
candidate.cpp is 220 B against 206: stores and call match; the slot address computation differs: ours keeps an
extra copy of nSlot (rdi) and a third base register (rbp); the original keeps rdi/rsi as the two array bases, rbx as
nSlot and copies it to rcx before the second lookup. `flag ? expansion : base` ordering matches the branch layout.
