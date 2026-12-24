
## 2r-lanes0709-esk (esk), 2026-12-17 01:48:00

Four compiles: Data-return helper213 B; direct repeated guarded item accesses234 B recovers native repeated unit copies/reloads; explicit zero setter parameter inert234; labelled compiler barrier222 worse, removed. Native setter values loaded R8 before branch while ours deferred inside and placedEAX; native initial first/second pointer copy order also reversed. No claim of actual backup original hierarchy.

## 2r-l36k (claude), 2026-12-24 08:28:14Z

# 0x1403929F0 notes (2r-l36k)

Same plateau as esk's try (61 differing lines, 234 vs 242 bytes). The original loads each value from the backup
(`mov r8d,[rbx+8]` and so on) right after the unit pointer and before the unit/type/data checks, as if the value
were evaluated at a call site and the helper inlined after; MSVC here sinks the loads into the store blocks. Tried:
an or/assign helper with a flag (ITEMS_SetItemFlag style), a data getter, values read into locals first, the SSE
Keep() no-op on every value, the helpers as static, plain and __forceinline functions. walk.py 240 s found nothing
(the one-line source gives it little to mutate; a multi-line rewrite might help it).
