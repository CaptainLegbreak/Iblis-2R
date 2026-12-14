
## 2r-8hy5 (claude), 2026-12-14 15:58:59

# 1400D8130 re-apply slot bindings (8 slots of 0xB8 at +0xDB4)

Same size and logic. The loop's base register differs: the original points rbx at +0xDD0 (the second
binding's active flag) and uses negative offsets; ours points it at the slot start (+0xDB4), which
moves every displacement and the call positions. Loop IV / PGO layout (base choice).
