
## 2r-7a4c (claude), 2026-12-13 23:54:20

# 0x14120EE60 (lite protobuf serialize: message field, bool field 12, unknown fields)

Closest: 117 vs 114 bytes (candidate.cpp). Structure, has-bit tests (byte test, then `shr eax,1; test al,1`
via HasField()/HasValue() accessors as in matched 0x1411BD720) and the unknown-field tail call all match.

Residue: the original keeps the running target pointer in r8 from entry (`mov r8,rdx` before the first branch,
`mov r8,rax` after each call, `mov rdx,r8` before the tail call), and loads the sub-message straight into rdx.
Ours keeps the target in rdx and shuffles it into r8 before each call. The call to sub_14121AE30 is made with rcx
left as `this` (never set), the same LTCG-dropped-argument shape as 0x14128BB80. Tried: a local copy of the target,
the fallback expression inline in the call, and a const& field() accessor.
