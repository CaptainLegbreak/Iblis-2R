
## 2r-7a4c (claude), 2026-12-22 13:40:26Z

# 0x1400FD660 notes

Client handler for a "set skill" message {unit id +2, left flag +6, skill +7 (u16), value +9}: finds the player (0x14006DD30(id, 0), asserts type 0), drops the message when the hand's tick (+0x210 left / +0x214 right) is newer than 0x141EC1638, and for the local player (feature byte 0x141EBE4B7) clears a skill that has no key binding (skills outside 0x165..0x16C and not 0x172, bound byte +0x20 of the 0x78-byte slot at state +0x1610, 0x1401501D0(false, skill, -1) == -1) and reports it with 0x1401488E0(0x3C, left ? 0x80000000 : 0, -1); then 0x140290290 / 0x140290350(player, skill, value).

Closest try (best.cpp) differs only in how -1 is formed: the original uses `mov r8d,-1` / `mov esi,-1` where we get `lea r8d,[rcx-1]` and reuse eax (known -1 after the compare). Tried an unsigned return type and reordering the call.
