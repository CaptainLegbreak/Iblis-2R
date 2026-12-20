
## 2r-cz7q (claude), 2026-12-20 12:41:45

World position of a tile point: pos = ((x+dx)*10, 0, (y+dy)*10, 0); if the record with the tile's id (+0x1B8) is found
by the binary search 0x140538160 (records 0x2B0 B at this+0x68/+0x70), pos += axis * (4 * dot(h*(0,1,0,0), axis))
with axis = (0.612372, 0.5, 0.612372, -0) and h = record+0x38; returns (x, y, z) by hidden pointer.
Needed (in the best source): 0x140538160 defined in the unit as `static __declspec(noinline)` with its verified body
(the original keeps xmm1..3 live across that call), and an inline Find() that returns End() when the key is not there.
Remaining (259 vs 282):
- Prologue: the original saves rbx/rsi in home slots (mov [rsp+0x18]/[rsp+0x20]) and pushes only rdi; ours pushes.
- End pointer: the original computes it (imul rbx) first, before the position; ours after.
- Return: the original builds the Vector3 in the stack slot (z stored to [rsp+0x28] and copied as a dword, x/y via
  unpcklps + movsd); ours stores three floats. Tried a ctor-built Vector3, a named result, `*(Vector3*)aPos` (adds
  /GS), a const-ref copy.
- Multiply order: the original multiplies the broadcast height by the (0,1,0,0) constant from memory; ours loads the
  constant into a register first.
