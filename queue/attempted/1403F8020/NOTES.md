
## 2r-8osc (claude), 2026-12-22 22:04:04Z

All else is equal. 0x1403EFEE0's argument 1 (the owner) is in ltcg_proved_args.json; the register form of what tools/stackargs.py does for stack arguments would settle it.
Needed: C++17, the damage type of 0x1403F8DA0, unsigned class id with an early -1.
Tried: the owner as null, missile, unit; the call through a helper; asmclimb.py for 900 rewrites.

## 2r-l39k (claude), 2026-12-24 03:24:31Z

# 0x1403F8020

- Equal but for one pair: after the dropped argument 1 of 0x1403EFEE0 (in the reviewed table) is taken out, `mov rcx, <game>` and the store
  of the last zero qword of the damage callback stand the other way round. The setup we still schedule sits between them; the value
  passed, the position getters' place and four ways to write the zero fill (216 variants) change nothing.
- lane24-left-out does not help as it is: it refuses a callee that also takes an argument on the stack ("takes a later argument on the
  stack"). The same limit stops 0x1403FB380, 0x1403FC9C0 (0x1404156A0) and 0x1403F1DF0 (0x1403F1C10).
