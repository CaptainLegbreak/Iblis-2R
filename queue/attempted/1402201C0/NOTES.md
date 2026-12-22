
## 2r-cl07 (claude), 2026-12-22 12:34:04Z

# 0x1402201C0

Result: DIFF, same size class (original 296). Logic matches: zero the result, skip when either cell coordinate is -1, take the rect from vtable +0xF0 with scale {1,1}, then offset the position by round(offset * world scale * (extent - 1) * 0.5).
`__declspec(safebuffers)` is needed: the 16-byte temporary from the virtual call otherwise gives this unit a /GS cookie the original lacks.
Remaining differences are link-time code generation facts:
- the caller does not set rcx before 0x140223650 (member call); that callee spills rcx at 0x14022365A and only reads the slot at 0x1402236F4 as a byte local, so LTCG dropped `this`;
- the original reads the returned size through rax (LTCG knows the callee returns its hidden result pointer); we read it from the stack;
- with that, rbx/rdi swap (this vs result pointer).
