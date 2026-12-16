
## 2r-c1a7 (claude-cloud-c1), 2026-12-16 14:59:40

# 0x14035ECA0 — send packet 0x8D (unit id + party id) to a player's client

Status: released (not equal).

candidate.cpp matches every instruction except the stack slot of the 7-byte packed packet: the original
keeps it in the rdx home slot (rsp+0x48), ours lands in the rcx home slot (rsp+0x40). Branch layout is
right when the !pUnit case is written first (if/else).

Tried: ternaries, if/else, defaults then overwrite, inline SendToClient helper (sibling 14036B560 style),
packet constructor, by-value packet maker, aggregate init, extra unused params (3 and 4), swapping param
order, range local declared first, a copy of pPlayer. None moved the slot.
