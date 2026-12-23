
## 2r-l35k (claude), 2026-12-23 22:32:16Z

## 2r-l35k, Dec 23
No Codex pair. Lambda operator()(int nSlot) over {pUnit, ?, pGame}: false in state 186; slot count 13 for players
else 11, and in the classic version (+0x106 == 1) 11 for players else 0; slot must be 1..count-1; form = 11, or for
a player sub_27F560(pUnit, 0, version != 1); the slot picks a 16-byte rectangle at offset 0x64/0x78/0x3C/0x28/0x50/
0x8C/0xA0/0xB4/0xC8/0xDC/0x28/0x50 (slots 1..12) in the form's 0xF0-byte record (tables +0x15A8); true unless all
four ints are negative. best.cpp gets the jump table without a range check (`default: __assume(0)`), the version
part and the reload of the unit.
Left: (1) the image tail-duplicates `mov r8d,[rcx]; mov rax,rcx; jmp` on three failing paths of the state test and
sends the type-switch miss through a second null test; ours merges them. (2) frame 0x40 vs our 0x30 (something
32 bytes or two 16-byte locals; a struct with a trailing int or an array made /GS or no change). (3) the rectangle
fields are read as qwords from the stack copy (`mov rax,[rsp+20h]; shr rax,20h`), test order bottom, left, right,
top; a two-Coord layout gave no change.
