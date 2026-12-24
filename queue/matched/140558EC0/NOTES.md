# 0x140558EC0: manager of a type-erased float stored in place (ops 0-8, as verified 0x1404D1460 / 0x140563CB0:
# copy 0/1, compare addresses 3, address 4/5, make a reference 6/7 with managers 0x140563CB0 / 0x140563D90, type 8)

candidate.cpp: 220 vs 224 bytes. Right: the storage address taken before the switch (`lea r8,[rdx+8]`).
Left: the copy (ops 0/1) is `movss xmm0,[r8] ... movss [rbx+8],xmm0` in the original; ours copies through eax
(tried a plain assignment, placement new of float, a float local).
Same shape (float copied with movss) at 0x1404DA7E0, 0x140558490, 0x14068D030, 0x14068DD00, 0x14068DDE0, 0x140856D60:
whatever fixes the copy should match all seven.
