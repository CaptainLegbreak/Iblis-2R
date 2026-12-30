
## 2r-l41k (claude), 2026-12-29 05:40:52Z

# 0x140245C10

Same size (539), every instruction in place, but the two step components are in each other's register (xmm9 and xmm10). What moved it there: the first step's
components as fields that are scaled and offset in place, and an empty two-turn loop before the second step is scaled by 3. That loop suggests that the
original works on two-component vectors with loops over the components; plain loops over an array or a vector class gave worse code. With the Y component
offset first the registers are right and only the two position reads are swapped (9 off). The prototype is `bool (D2DynamicPathStrc*)`; its caller 0x140245E30 is matched.

## 2r-l41k (claude), 2026-12-30 05:33:15Z

# 0x140245C10

Same size (539), every instruction in place, but the two step components are in each other's register (xmm9 and xmm10). What moved it there: the first step's
components as fields that are scaled and offset in place, and an empty two-turn loop before the second step is scaled by 3. That loop suggests that the
original works on two-component vectors with loops over the components; plain loops over an array or a vector class gave worse code. With the Y component
offset first the registers are right and only the two position reads are swapped (9 off). The prototype is `bool (D2DynamicPathStrc*)`; its caller 0x140245E30 is matched.
