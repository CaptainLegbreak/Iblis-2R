
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:13:28

# 0x140413FB0 (lane 2r-l4k9)

Unit filter callback: unit must be a player or monster (switch on type), without flag 0x10000 at +0x124, not dead
(player modes 0/17, monster modes 0/12, others flag 0x4000000 at +0x128, as a switch in an inline IsDead), with flag 4;
then tail-calls sub_140379B10(game, origin, unit, true). Uses the Unit layout of the verified 0x140413CA0.

best.cpp: same length, every instruction equal except the register choice. The original moves origin (rdx) to r10
and loads the flags into edx; ours moves game (rcx) to r11 and loads the flags into ecx (5 bytes). Tried: an unused
4th parameter, a flags local, an int literal for the bool, if/else and switch forms of both helpers.
