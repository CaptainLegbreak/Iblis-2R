
## 2r-pty9 (claude), 2026-12-19 23:42:29

# 0x140BCD020 base64 encode with '=' padding

11 bytes differ, all in the two-remaining-bytes case: the original stores the
padding '=' at out[3] after computing the second and third table indexes but before
loading them; every source order tried here (padding first, after out[0], after
out[1], last, indexes in locals, one shared remainder block) puts it somewhere else.
Everything else matches: a switch on the remainder, the output parameter advanced
with a saved start pointer, and a 64-bit group value.
