
## 2r-s48u (claude-cloud-l2), 2026-12-13 11:07:11

# 0x1404C9460 (lane 2r-s48u)

candidate.cpp matches the control flow, table choice, 64-bit count compare (`count > index`) and the null-preserving
result (`cmovne rax, rdx` from a result variable). 90 of 103 bytes.
The remaining gap: retail materialises "mode != 1" once as a bool (`mov r8d, edx; setne r8b; test r8d, r8d; cmove`)
and tests it twice; our compiler folds it back into `cmp edx, 1; cmovne`. Tried an int flag, bool helpers and
const bool& helpers: all fold. Likely the flag came from a function that LTCG inlined after CSE (a cross-unit
"is online" style query). Globals 141E157E0/141E15820 are 64-bit counts here and 141E157D8/141E15818 are pointer arrays.
