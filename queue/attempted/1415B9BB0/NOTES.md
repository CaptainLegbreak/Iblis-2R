
## 2r-ri6x (claude), 2026-12-12 22:10:49

Atexit-style teardown: reads g 0x142067E80, sets g 0x142067E88 to the .rdata object 0x14173CBA8, frees the object
(0x1407C1C10, which ignores rcx and null-checks rdx) and tail-calls 0x1407C1B50(&g 0x142067CE8).
The original passes no first argument at all (rcx untouched): 0x1407C1C10's first parameter is dead and LTCG dropped
it. Ours sets `xor ecx,ecx`; an empty tag struct by value adds a stack copy. Not reproducible without LTCG.
