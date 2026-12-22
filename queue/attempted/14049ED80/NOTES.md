
## 2r-8osc (claude), 2026-12-22 21:36:34Z

The flow and all constants are right. Needs the 64-bit roll and the unsigned limited roll (see 0x140489520). The range is read from the record each time, so the skill is used in place, not through a helper with a range parameter.
Tried: difficulty as byte, int and 64-bit; accessors for the record's arrays; the seed taken again for each roll.
