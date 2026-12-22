
## 2r-8hy5 (claude), 2026-12-14 06:34:20

# 0x1406AF460
Refreshes active children, then (when no target is set) builds the target and passes it a float from sub_1406B1C80 with a true flag. The candidate differs in 9 bytes: the original loads pTarget into r11 and keeps it there across the call to sub_1406B1C80, which only LTCG knows leaves r11 alone. Our build has to keep it in a saved register. Family: LTCG register knowledge. Released.

## 2r-m14k (claude), 2026-12-22 11:38:05Z

- The target pointer stays in r11 once the body of 0x1406B1C80 is in the unit (with its own callees 0x1406AFFA0 and 0x140667940).
- That callee is one store away from its own bytes: with the rectangle's position set by `memset(&tRect.tPosition, 0, 8)` ours
  drops `mov [rsp+20h], rax`; with two int zeros ours stores an immediate and reloads. `(float)fabs` gives its andps.
- Then only the place of `mov r8b, 1` is left here (pass the value through a small inline wrapper).
