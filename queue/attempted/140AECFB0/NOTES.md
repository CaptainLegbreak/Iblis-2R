
## 2r-6yyw (claude), 2026-12-12 05:25:29

Original tests the null pointer path first in the layout (jne to the load) and still does test eax,eax/sete on the null path, reusing the zero in eax; ours puts the load path first. Same bytes, other order: tried a ternary (both orientations), an if/else with early return, an int local set in an if, and the pointer cast to int as the null value. Possibly an inlined accessor from another file (LTCG).
