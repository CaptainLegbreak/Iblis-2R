
## 2r-l7c7 (claude-cloud7), 2026-12-13 13:33:48

# Notes

Make, id outside: 5x Payload_140C2D9A0 (0x5D060) at bound 0/0x28/0x50/0x78/0xA8, int @0xA0, tail @0xD0. Body matches instruction for instruction, but retail's prologue saves rbx, rbp, rsi, rdi and pushes r14 (event in r14, source in rsi), saving registers it never uses. Ours saves only rbx/rsi/rdi. Likely a PGO/LTCG leftover (an inlined callee optimised away late); not reproducible from plain source here.
