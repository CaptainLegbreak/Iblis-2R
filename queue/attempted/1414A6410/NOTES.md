
## 2r-uct3 (claude), 2026-12-27 09:37:14Z

The published text of JsonCpp 0.5.0 with `__declspec(noalias)` (non-original) on addError. Every instruction is equal.
match.py removes the `xor edx, edx` before string::insert (0x1413B42F0, a dropped argument) but does not move the offsets in `$ip2state$` that lie after it,
so they read 2 too high. The same gap as in 0x1414A32B0 and 0x1414A4170. Nothing to change in the source; submit again once tools/ltcg.py strip() moves those offsets.
