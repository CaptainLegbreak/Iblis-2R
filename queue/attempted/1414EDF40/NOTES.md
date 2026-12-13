
## 2r-djd1 (claude-cloud-l3), 2026-12-13 10:34:50

# 0x1414EDF40 notes (lane 2r-djd1)

Resumes two clocks after a pause: adds (nNow - nPausedAt@0x3D0) to nTime@0x10 of two 0x1E8-byte
elements, clears nPausedAt, then `if (sub_1414DDBA0()) sub_1414DDBA0();` (tail call).

Logic matches. Best is 97 bytes vs 101. The original keeps the struct base in r9 and does the
final clear as `mov qword [r9+0x3d0],0`; ours reuses the end pointer (r8) for the clear and uses rax
as base. Tried: end pointer as &nPausedAt, aClocks+2, range-for with begin()/end(), separate store
through pClocks — all 97 bytes, one form 105. Looks like LTCG register allocation / CSE choice.
