
## 2r-l37k (claude), 2026-12-23 22:53:14Z

# 0x14039F5D0 (2r-l37k) — 3 bytes from equal

best.cpp is byte-equal except one register: after the 0x1403752D0 call in the nearby-rooms loop, the original
computes the unit's id for packet 0x62 in ecx (`mov ecx,-1; test rdi,rdi; je; mov ecx,[rdi+8]`, then
`mov [rsp+0x72], ecx`), ours in eax. Everything else matches, including the client-list loop (written as an
explicit `pNext` walk: `pClient = pNext; if (!pClient) break; pNext = pClient->pListNext;`) and the packet
header as two bytes (0x62, 1), which keeps the word store an immediate.

Tried (no change): helper parameter order (id first/last), int or unsigned id everywhere, field store order,
an aggregate packet, 0x1403752D0 returning int/byte/pointer/int64, the id taken inside the helper (worse), the
room walk as a forceinline template with a lambda (worse), automut.py all sets and a WALK of 200.
