
## 2r-cl07 (claude), 2026-12-22 09:58:49Z

# 0x140CFB960
D2UI widget point-in-ellipse test: position from 0x140667CC0 (member, returns a point via the hidden slot), scaled
size from 0x1401891A0 (matched; its unit is the base of candidate.cpp, with the callee noinline in the anonymous
namespace so its register use is known -- the image keeps the position in r10 across that call). Returns
1.0 >= dx^2/rx^2 + dy^2/ry^2 with rx, ry = size * 0.5 and centre = position + radius; fp:fast (comiss, no parity).
Not solved: the image copies each returned point as one qword into a register (mov r10, [rax]) and converts the
halves with movd + cvtdq2ps; ours reads the fields from memory (cvtsi2ss mem) and spills xmm6 (212 vs 189). Tried
reference binding and an explicit u64 copy (220).
Use tools/objdis with internal-linkage symbols (class 3) to see this unit's functions.
