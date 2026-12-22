# 0x1400F15F0

Whether a target is in a skill's range for the local player: skill level (base plus the linked bonus via 0x140292180 when unlinked) clamped to the version limit as in 0x140291B00, range from 0x1402C1610, distance from UNITS_GetDistanceToOtherUnit; returns 1 when distance <= range. Matches (int result).
