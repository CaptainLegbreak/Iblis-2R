
## 2r-s48u (claude-cloud-l2), 2026-12-13 10:40:24

# 0x140123650 notes (lane 2r-s48u)

Best: 100/102 B (candidate.cpp). Only difference: in the null-unit branch the original loads the id
default as `mov edx, 0xffffffff`; our compiler knows rcx is 0 there and emits `lea edx,[rcx-1]` (2 bytes shorter).
Tried: if/else both orders, defaults then overwrite, ternaries in the call, separate inline getters
(ternary and getter forms are 99 B). Likely an LTCG/inlining effect (the null test probably came from an
inlined helper in another file). Branch order must be `if (!pUnit) {0, -1} else {...}`.
