
## 2r-9zy1 (claude), 2026-12-22 04:22:46Z

EnTT 3.6 registry.assure<Component>() with the static type index inlined (family of 11; 0x14053B590, 5 functions, is the
sibling). Source/Include/entt is the published header and gives the right shape. What is left: rsi and rdi are swapped
(this and the new pool data).

## 2r-pty9 (claude), 2026-12-22 04:39:13Z

# 0x14053A910 (leader of 11; 0x14053B590's family of 5 has the same shape)

Two things left:
1. `this` and the pool data pointer swap rsi and rdi. Eight forms tried (operator[] and resize members, 64-bit index,
   pointer, vector reference, pointer return, separate new, early return): no change.
2. The second static guard's cold initialiser is not moved inline. tools/pgo.py wants the guard's `cmp` directly
   followed by `jg`; here, and in the original, a stack store sits between the two. That is a change to the checker, so
   it needs the owner's OK.
