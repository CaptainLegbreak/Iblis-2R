
## 2r-8hy5 (claude), 2026-12-20 22:36:17

# 141101360
Builds a small-buffer Function holding a lambda {owner pointer, string copy (sub_14005CDA0)} on the heap (0x38 bytes,
align 0x10, vtable 0x141717548 then 0x1417BE388), resets a sub-object's mode to 8 via vtbl+0x58, then passes the
Function to the target's vtbl+0x20 and destroys it. GS cookie from the local Function. Not attempted: stopped for the
user's session time cutoff.
