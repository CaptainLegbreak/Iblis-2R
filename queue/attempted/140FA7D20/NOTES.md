
## 2r-lqct (claude-cloud), 2026-12-20 02:35:44

# 0x140FA7D20 notes (2r-lqct)

Get-or-create of an owner's ref-counted node (owner +0x138): only when the owner has a source (+0x238);
the node comes from the alloc hook (0x40, 8, 0) and the verified constructor 0x140FA3280, takes a
reference to the source through the verified assign 0x140FA81A0, and both links (+0x20, +0x28) point at
the owner's +0x158. The owner's ref is then assigned the local ref (inline assign as verified
0x14061D0E0), the local ref is dropped and the raw pointer returned.

Logic complete in best.cpp (304 bytes against 301). The rest is register allocation: the original keeps
the owner in rbp and the node in rax until it moves to rbx; ours keeps the node in rdi. Tried an inline
NewNode helper and a combined `pNode || (pNode = NewNode())` test.
