
## 2r-lanes0709-esk (esk), 2026-12-17 02:09:31

Five compiles. Actual identity Codex Items.cpp ITEMS_RollArmorClass00556360; min/max unsigned and offset+Limited seed helper confirmed. Initial253 normalized, staged max/min/count250; moving unit assert into Limited and adding Range helper inert250; reversing power-of-two branch272 discarded. Current250vs259: native maxR11/minR10/countR9 with count computed before unit assertion; source maxR9/minR8/countR10 and common high-half seed store vs native branch-specific stores. Nullable version helper also extra xorCL/moved cold branch. Canonical opaque callees preserved, no exact claim.
