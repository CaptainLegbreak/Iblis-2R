
## 2r-s48u (claude-cloud-l2), 2026-12-19 22:48:57

# 0x14083F7E0 (lane 2, 2r-s48u)

Constructor of a 0x28-byte task object: a type-erased callable (Callable_140170700, manager/data/extra) plus a
done function (0x18) and an owner (0x20, from sub_140818380). It default-initializes itself (empty manager
0x140078600), builds a temporary from a lambda (manager 0x140857CE0, data = the argument, done = no-op
0x140063C80, owner = sub_140818380()), swaps the callables with sub_140170700, swaps done/owner field by field,
then destroys the temporary (owner->+0x90 release of manager op 4, then manager op 2).

candidate.cpp has the whole body right except store scheduling in the first 0x30 bytes: the original keeps
`this` in rbx and zero in rcx, and interleaves self stores (+0x10, +0, +8, +0x18, +0x20) with the temporary's
stores, the argument store to [rsp+0x28] coming last before the call. I tried all store orders of the self init
(120) and the temporary (6), and Callable default/template constructors (24 combinations); best first diff is +0x27.

Matcher note: two constructors of one class collide by name (tsym[0] picks the wrong one), so the temporary's
constructor is a template (undecorates differently).
