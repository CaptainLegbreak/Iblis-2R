# 0x14043C980

Monster AI step: when the AI parameter wake frame (+0x44) is before the game frame (+0x170) it starts slot 0 of the unit (0x14038CB80) and sends the mode change with x/y cleared (0x14038C4A0, 1); otherwise, with a target (+0x10), the unit asserted, distance (+0x20) under 25 and a seed roll under 60 out of 100, it uses the skill from +0x28 (mode +0x1D4, skill +0x1C4) on the target (UseSkill 0x1403D4660); else it waits 10 (0x1403D47E0).

The roll is an int from an unsigned modulo (signed compare with 60).
