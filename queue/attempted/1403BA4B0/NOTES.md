
## 2r-l36k (claude), 2026-12-24 07:58:38Z

# 0x1403BA4B0 notes (2r-l36k)

Sends packet 0x11 {unit type byte, unit id, 16-bit value} to the client: the unit's first stat list flagged 0x80
(extended lists only), stat 0xB2 through the inline GetStat (0 when the record is missing, return when negative), the
value checked against the data tables' count at 0x1268. candidate.cpp is two instructions off: the original loads
the unit id (`mov ecx,[rdi+8]`) before the type (`mov eax,[rdi]`, a full dword, stored as a byte); ours loads the id
after the type store. Keep(pUnit->type) (the SSE no-op from 0x140343660) already gets the dword load. Tried: aggregate
init, a SetPacket helper, locals in both orders, Keep on the id too, walk.py 240 s (no gain).
