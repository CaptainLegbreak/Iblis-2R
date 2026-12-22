
## 2r-s48u (claude-cloud-l2), 2026-12-22 01:56:44Z

# 0x1405C7A70: manager of a type-erased float stored in place (ops 0-8, as verified 0x14053FD00 / 0x1405D2860:
# copy 0/1, compare addresses 3, address 4/5, make a reference 6/7 with managers 0x1405D2860 / 0x1405D2940, type 8)

candidate.cpp: 220 vs 224 bytes. Right: the storage address taken before the switch (`lea r8,[rdx+8]`).
Left: the copy (ops 0/1) is `movss xmm0,[r8] ... movss [rbx+8],xmm0` in the original; ours copies through eax
(tried a plain assignment, placement new of float, a float local).
Same shape (float copied with movss) at 0x140549040, 0x1405C7040, 0x1406FCC60, 0x1406FD930, 0x1406FDA10, 0x1408C8260:
whatever fixes the copy should match all seven.
