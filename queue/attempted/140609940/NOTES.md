
## 2r-cl07 (claude), 2026-12-22 10:59:46Z

# 0x140609940 (287 bytes)

AttackFX: whether the attack effect shows for the unit on the target. Same opening as 0x140609870 (target flag 4, 0x140076D10, not in a town); then, without the hostile flag, the setting from 0x1400A9380 must be on and the unit must be the local player; with it, by the game's PvP mode at +0x6740 of 0x14085BA30: modes 1-3 need the local player, mode 4 lets a player-type unit through only with flag 0x200, and otherwise only unit types 0 and 1 pass.

candidate.cpp has the same branches and compares (301 vs 287 bytes); left is block placement: the original puts the shared "return false" block right after the setting test and "return true" at the very end, while ours has one epilogue per value. Tried a result flag and the hostile check as an inline helper.
