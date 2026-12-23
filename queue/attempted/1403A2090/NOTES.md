
## 2r-l33k (claude), 2026-12-23 22:06:49Z

# 0x1403A2090 PLRSAVE2_WriteIronGolemSection (chat 2r-l33k)

candidate.cpp: expansion test, magic 0x666B, the flag byte at pData+2, PLAYERPETS_GetFirstPetByType inlined
(UNITS_GetPlayerData with both asserts, the pet-type count at tables+0x1300 with the version assert, the pet lists
at playerdata+0x98, type 3 at +0x60, GetServerUnit type 1), class 0x123, the highest-level iron golem skill (90)
search (separate ifs: none yet / owner -1 / keep an owned one / cmovg on level +0x38), the first inventory item
when it is an item, then the serializer inlined: callback {vtable 0x141731C28, null}, item flagEx 0x8000 gives 0,
otherwise the bit writer {pData, size*8, 0, 0, 0} to 0x14027C790(item, &writer, 1, 1, 0, &callback), asserts on
the error and on a zero length, length = bytes + (bits != 0), flag cleared when <= 0.
Left (9 bytes over with the dropped `lea rdx` removed): our compiler puts the `version == 1` return at the end
(the image falls through to it) and keeps pEnd in rbp and a zero in rdi (one more saved register); the image keeps
pData in rdi, the flag pointer in rbx, pEnd in rsi and computes the size `sub esi,edi` before the 0x8000 test.
Tried: Codex's bHasIronGolem form (longer) and this if/else form with pFlag = pData + 2.
