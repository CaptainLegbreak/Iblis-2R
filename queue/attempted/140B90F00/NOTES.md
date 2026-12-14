
## 2r-8hy5 (claude), 2026-12-14 05:23:13

Finds a list entry whose name starts with the given key followed by ':' or ';' (strlen of the key, then for each node of the list at +0x340: sub_140BA0300(name, key, len) and the next character in [0x3A,0x3B]); returns the name or null. Not attempted beyond the run: the original keeps the list cursor in volatile r11 across the call to sub_140BA0300 (LTCG knows the callee leaves r11 alone), so it saves only rbx/rsi/rdi; our compiler must keep it in a saved register. Family: LTCG register knowledge across a call.
