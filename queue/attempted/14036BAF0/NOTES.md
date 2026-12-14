
## 2r-8hy5 (claude), 2026-12-14 12:06:50

# 0x14036BAF0
Builds a 4-byte header {0x5D, nValue, 2, 0}, and for a player unit (type 0) with a target sends the 6-byte packet
(header + zero word) to the event sink at g_141A04A30 (slot 5), after sub_14035FA10(target). Same shape as 14035EB80.
Best source (inline MakeHeader/MakePacket) matches size and every instruction except the stack slot: the original keeps
the header and the packet in the same home slot (+0x40) so the header copy is in place; ours puts the header at +0x48.
Tried building in the packet directly, a plain header local and inline helpers. Stack slot assignment (register allocation family).
