
## 2r-cl07 (claude), 2026-12-22 12:41:43Z

# 0x1404B3650

Result: DIFF (283 vs 296 bytes after the dropped assert argument). Logic matches: assert the unit, then when near roll the seed and attack (slot 4 at the target) under 80 of 100, when not near roll and walk to the target (0x14042C800 mode 2, flags 1/7) under 50 of 100, else 0x14042C5B0 delay 10.
The original keeps the seed's high-word store and the modulo in each branch and hoists only the multiply and low-word store above the near test. Our build also hoists the high-word store, so each branch is shorter.
Tried: one roll before the branch (273), one roll per branch (290, kept), percent helper, seed pointer local (317), assert inside a GetSeed accessor (assert disappears, 273), loading the near flag first.
