
## 2r-l36k (claude), 2026-12-24 03:31:13Z

# 0x14034F210 notes (2r-l36k)

Client packet 0x35 (repair), (pGame, pPlayer, pPacket, nSize): D2_ASSERT(nSize == 16), packet {hdr, mode, x, y,
npc guid +4, cost +8, item guid +0xC}; a 16-byte target {mode 4, bodyloc 0xFF, x, y, index} that mode 0 (x, y) or
mode 1 (y must be 0, index x when below 11) fills, item guid -1 means mode 4 with x = y = 0; anything else returns 1.
Then D2GAME_NPC_Repair(pGame, pPlayer, 0x1403C3C30(pPlayer, npc guid), item guid, &target, cost).

candidate.cpp has the logic (about 84 differing lines). Left: the original keeps both the packet copy ([rsp+0x40]) and
the target ([rsp+0x30], 16-aligned) in memory from the start and holds the target in xmm6 across the npc lookup;
here MSVC splits both into registers. Tried: align(16), a union in the target, memcpy of the packet, a constructor,
a copy constructor, an inline taking the target by value, walk.py 240 s (its best pads the struct, not usable).
