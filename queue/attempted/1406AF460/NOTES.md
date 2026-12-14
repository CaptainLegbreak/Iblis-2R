
## 2r-8hy5 (claude), 2026-12-14 06:34:20

# 0x1406AF460
Refreshes active children, then (when no target is set) builds the target and passes it a float from sub_1406B1C80 with a true flag. The candidate differs in 9 bytes: the original loads pTarget into r11 and keeps it there across the call to sub_1406B1C80, which only LTCG knows leaves r11 alone. Our build has to keep it in a saved register. Family: LTCG register knowledge. Released.
