
## 2r-gg31 (claude), 2026-12-12 23:12:41

# 0x14111C4D0

Looks up an entry from the source with the id at +0x2C0 of the config at +8, then tests it against the key that +0x10
points to; if either step gives null, clears the flag that +0x18 points to.

The original keeps the context pointer in r11 across both calls with no saved register and a plain 0x28 frame.
r11 is volatile, so this is link-time code generation knowing the callees leave r11 alone; a normal compile has to
save it in a callee-saved register. Not reproducible with /O2 alone.
