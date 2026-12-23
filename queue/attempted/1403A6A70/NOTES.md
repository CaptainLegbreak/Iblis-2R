
## 2r-l33k (claude), 2026-12-23 21:48:31Z

# 0x1403A6A70 PLRSAVE2_ReadMercData (chat 2r-l33k)

candidate.cpp has D2R's whole flow and every call: the 16-byte save record copied (flags, seed, name word, hireling
id word, experience), the hireling lookup 0x1402B5AA0(version, version != 1, id, level), the name wrap, Create
0x1403BE890 with bDead = flags & 0x10000, the pet info {seed, name, id} to 0x140363BB0(pPlayer, 7, merc id),
the unused player level read (the link dropped the 0x140250F10 total and kept only the 0x1400F94C0 lookup, so the
source has just the lookup, commented), the max level from tables+0x1500[0] with the version assert, the experience
stat 13 raise and send 0x1403BAAC0, the level loop with (n+1)*exp*n*n, then UpdateMerc 0x14039EE50, the dead
branch (flag, 0x140378920 mode 12, 0x1403AB0F0) and D2_ASSERT(0x14027D6D0(pMerc)); Remove 0x1403757F0 on failure.
Left (16 bytes longer, register and slot choices): the original keeps the copied record at [rsp+50h] and the pet
info at [rsp+40h] (ours the other way round), loads the seed as a qword from +4 into r12, and keeps the hireling id
from the first lookup in ebp for Create and the pet info (ours reloads it into r15). Tried: struct assignment,
Codex's `void* const tArg1` memcpy, a local for the id, declaring the pet info first, field order, one walk.py run.
