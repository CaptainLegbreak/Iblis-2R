
## 2r-uct3 (claude), 2026-12-27 09:37:32Z

The published text of JsonCpp 0.5.0 with `__declspec(noalias)` (non-original) on addError and `(!isNegative ? maxUInt : ...) / 10`. Every instruction is equal.
After match.py removes the `xor edx, edx` before string::insert (0x1413B42F0, a dropped argument), it takes the one-byte `nop` that marks the state change
after a call (+0x26D) for loop padding and pads it to three bytes; the offsets in `$ip2state$` after the removed setup would then be 2 too high as well.
Nothing to change in the source; submit again once tools/ltcg.py strip() handles both.
