
## 2r-8osc (claude), 2026-12-22 21:02:49Z

What mattered: 0x140485FC0 takes the AI parameter as its third argument (r8 is never set, it still holds it); both rolls get the seed through UNITS_GetSeed(pUnit) again; the roll stores the high half before the low half; the step count is reassigned (`if (!nSteps) nSteps = 1;`), not chosen by a conditional.
Tried for eax/ecx: locals of the range in four types and three places, accessors, in-range helpers, reversed compares, nested ifs, signed and unsigned distance.
