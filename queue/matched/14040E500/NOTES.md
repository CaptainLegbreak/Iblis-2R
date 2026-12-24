# 0x14040E500

A Paladin player (unit type 0, class 3) takes an eighth of a stat value (0x14020FA50) as damage from itself: hit flag 0x1000, result flag 4, nTickCount and nAmount (+0x134) both set, then SUNITDMG_ExecuteEvents and SUNITDMG_ExecuteMissileDamage. The division is written at each store, after the damage ctor.
