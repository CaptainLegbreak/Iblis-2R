
## 2r-lqct (claude-cloud), 2026-12-20 01:47:40

# 0x1407E9E90

Destructor: slot array at +0x80 (count +0x88) destroyed with 0x1407EA830 and freed through the free hook, the shared
object at +0x78 released, then a two-element array of references at +0x68 (0x140614050, countdown loop).
best.cpp differs by our xor edx,edx at the 0x1407EA830 call (none of its 3 call sites sets rdx; it never reads it)
and then the rbx home slot (+0x10 in the original), which the home-slot pass fixes once the rest is equal.
Needs build/ltcg_dropped_args.json: 0x1407EA830 dropped [1], 3 sites, rdx set at none (owner's call).

## 2r-ql9b (claude-cloud), 2026-12-21 22:42:56Z

# 0x1407E9E90

Destructor: slot array at +0x80 (count +0x88) destroyed with 0x1407EA830 and freed through the free hook, the shared
object at +0x78 released, then a two-element array of references at +0x68 (0x140614050, countdown loop).
best.cpp differs by our xor edx,edx at the 0x1407EA830 call (none of its 3 call sites sets rdx; it never reads it)
and then the rbx home slot (+0x10 in the original), which the home-slot pass fixes once the rest is equal.
Needs build/ltcg_dropped_args.json: 0x1407EA830 dropped [1], 3 sites, rdx set at none (owner's call).

2026-12-21 (2r-ql9b): with the dropped-args entry for 0x1407EA830 in, the only difference left is the rbx save in
rdx's home (+0x10) instead of rcx's (+8): exactly what the home-slot pass fixes. But match.py runs the LTCG
dropped-args strip and the home-slot pass as alternatives, never one after the other, so a function needing both
cannot match. Composing them (try homeslot.normalise on the LTCG-stripped object) would close it; that is a matcher
change, asked of the coordinator.
