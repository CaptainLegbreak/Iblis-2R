# 0x1407720B0

Destructor: two slot arrays at +0x18/+0x28 (count at +0x20/+0x30) destroyed with 0x140772790 and freed through
the free hook, then the shared object at +0 released. best.cpp differs only by our xor edx,edx at the two calls:
0x140772790 never reads rdx and its only two call sites (both here) leave rdx unset.
Needs a build/ltcg_dropped_args.json entry: 0x140772790 dropped [1], sites 2, set_counts [2, 0, 2, 0]
(owner's call; asked through the coordinator).
