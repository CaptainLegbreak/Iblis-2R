
## 2r-ri6x (claude), 2026-12-12 22:10:49

Atexit-style teardown: reads g 0x142067E80, sets g 0x142067E88 to the .rdata object 0x14173CBA8, frees the object
(0x1407C1C10, which ignores rcx and null-checks rdx) and tail-calls 0x1407C1B50(&g 0x142067CE8).
The original passes no first argument at all (rcx untouched): 0x1407C1C10's first parameter is dead and LTCG dropped
it. Ours sets `xor ecx,ecx`; an empty tag struct by value adds a stack copy. Not reproducible without LTCG.

## 2r-t01a (claude), 2026-12-16 13:25:18

Atexit destructor registered by `0x1407C14D0` (`lea rcx, [0x1415B9BB0]` at `0x1407C1527`), so it genuinely takes `void`.

Verified callee `0x00000001407C1C10` (`Deleter_1407C1C10::operator()(Object_1407C1C10* pObject) const`, `queue/matched/1407C1C10/candidate.cpp`) is an empty deleter whose `this` pointer (`rcx`, arg 0) is unused.

All 3 direct call sites of `0x00000001407C1C10` in the image drop arg 0 (`rcx`) and set only `rdx`:
- `0x14005EA98`: `mov rdx, [rsi+0x1a0]; mov [rsi+0x1a0], rbp; test rdx, rdx; je +7; call 0x1407c1c10`
- `0x1407C1298`: `mov rdx, [r14+0x1a0]; mov [r14+0x1a0], rsi; test rdx, rdx; je +7; call 0x1407c1c10`
- `0x1415B9BCE`: `mov rdx, [0x142067E80]; ...; test rdx, rdx; je +7; call 0x1407c1c10`

Evidence for `build/ltcg_dropped_args.json` (`manual: true`):
`"0x00000001407C1C10": {"name": "Deleter_1407C1C10::operator", "dropped": [0], "sites": 3, "set_counts": [0, 3], "manual": true}`

With `Deleter_1407C1C10 tDeleter; tDeleter(pObject);` in `candidate.cpp`, every byte outside `lea rcx, [rsp+0x30]` matches `0x1415B9BB0` identically (56 bytes vs 51 bytes; `ltcg.strip()` removes `lea rcx, [rsp+0x30]`). Also tested defining `0x1407C1C10` `static __declspec(noinline)` in-unit: MSVC non-LTCG `/O2` does IPRA for register preservation but does not eliminate unused argument setup (`xor ecx, ecx` remained, 53 bytes vs 51 bytes).
