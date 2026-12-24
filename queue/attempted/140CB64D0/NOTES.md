
## 2r-5d28 (claude), 2026-12-12 21:45:25

`if (sub_D37850(pArg, pObject + 0xA8, pArg3, pObject)) sub_D391F0(pObject);` (tail call).
The original passes pObject in r9 and uses r9 again after the call (`mov rcx, r9` before the tail jump), with no
saved register: r9 is volatile in the x64 convention, so the compiler relied on knowing the callee leaves r9 alone.
That is LTCG's interprocedural register allocation (/GL + /LTCG); compiled per unit we must keep pObject in rbx
(push rbx, 53 bytes). Not reachable without the callee in the same unit; it may match if sub_D37850 can be
written inline in this unit with its real body and the compiler then inlines it (the original has a call, though).
