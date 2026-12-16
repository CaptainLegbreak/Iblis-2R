# 0x14030D690 slot check
- An inline Contains() returning true/false gives the `mov cl,1` / `xor cl,cl` join; `return bFound != pSlot->bEnabled ? false : bFound;` gives the cmovne. `==` with the arms swapped tail-duplicates instead.
- The D2_ASSERT lea rdx is handled by the LTCG dropped-argument rule in match.py.
