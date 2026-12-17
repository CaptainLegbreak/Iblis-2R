
## 2r-lanes0709-esk (esk), 2026-12-16 18:40:56

Gameplay collision/flag cleanup callback: input unitRDX, clearflags124 bits0xE whennonnull, getY thenX (static path types2/4/5 useint+0x14/+0x10; dynamic usesuint16+6/+2 andnull=>0), UNITS_GetRoom thenroom helper2AC920(room,x,y,0x1000), returnint1. Baseline155 vs157. Original copiesunitR9 andusesRDX forpath thenexplicitnullpath zero; ours keepsunitRDX andpathR8, omitszero-copy. Factoring real PATH_GetX/Y functions leaves155 B. No unproved casts/barriers or fake pointer aliases attempted.
