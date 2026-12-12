
## 2r-gg31 (claude), 2026-12-12 23:36:46

Logic and layout match the original instruction for instruction. The only difference is
register allocation: the original keeps `this` in r11 across the call to
sub_140711FE0 (no push/pop, 0x28 frame), which only happens when LTCG knows the
callee leaves r11 alone. Plain compilation saves it in rbx instead. Not reachable from source.
