
## 2r-7a4c (claude), 2026-12-14 00:06:33

# 0x140D05840 (draw: seven slots, then visible children through vtable slot 3, when the panel is visible)

Closest: 24 bytes, same size (candidate.cpp). The panel's own flag at +0x51 is read with `movzx eax,byte; test al,al`
(twice) while the children's flag is a plain `cmp byte`; only a `volatile` panel flag reproduced the panel reads,
which is a guess. Residue: rbx is pushed in the original's prologue (`mov [rsp+8],rbx`, every exit through one
epilogue); ours shrink-wraps it after the first visibility test. Tried: early returns, nested ifs, an inline
DrawChildren helper with an IsVisible() accessor, a do-while slot loop. Without volatile the body is 99 bytes (cmp).
