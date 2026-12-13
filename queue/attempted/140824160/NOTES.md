
## 2r-7a4c (claude), 2026-12-13 23:41:22

# 0x140824160 (run two stored callables, store the result, update, then finish)

Each callable is held inline or, with bit 0 of the first word set, through a tagged pointer (holders at +0xF0 and +0xC8). The free-function helper with a byte tag test reproduces the body exactly.

Closest: 115 vs 114 bytes. The only difference is the last call: the original tail-jumps to sub_1408241E0 (the address-taken argument and local do not block it, so this is an LTCG tail call); our build calls and returns, and spills edx before the push instead of after. Tried const& callables, a block scope, a local copy of the argument.
