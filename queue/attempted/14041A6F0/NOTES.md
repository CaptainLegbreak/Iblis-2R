
## 2r-c104 (claude), 2026-12-23 03:29:28Z

Codex body (SKILLS_SrvDo140_BaalTentacle), every block there; choose the position with two ?: expressions, not one if (that gives the original's shape).
The body of 0x140377340 is in the unit (noinline) because the original keeps rdx across the call.
Left: the original holds 0 in rsi from the start and uses it for every null and zero (rsi becomes the spawned monster in the loop, then 0 again), so
pUnit is in rdi and pGame in r14; ours has them in r14 and rsi. The first roll % 3 + 2 + difficulty is in ebx in that order.

## 2r-l33k (claude), 2026-12-25 04:40:08Z

68 off, 992 for 976 bytes: the path test is shared between both cases in the original
